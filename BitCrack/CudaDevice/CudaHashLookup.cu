#include <cuda.h>
#include <cuda_runtime.h>
#include <algorithm>
#include <math.h>
#include <vector>

#include "../KeyFinder/KeySearchDevice.h"

#include "CudaHashLookup.h"

#include "CudaHashLookup.cuh"

#include "../Logger/Logger.h"

#include "../Util/util.h"

#define MAX_TARGETS_CONSTANT_MEM 16
#define MAX_BASE58_PREFIX_RANGES 512

__constant__ unsigned int _TARGET_HASH[MAX_TARGETS_CONSTANT_MEM][5];
__constant__ unsigned int _TARGET_XPOINT[MAX_TARGETS_CONSTANT_MEM][8];
__constant__ unsigned int _NUM_TARGET_HASHES_OR_XPOINTS[1];
__constant__ unsigned int* _BLOOM_FILTER[1];
__constant__ unsigned int _BLOOM_FILTER_MASK[1];
__constant__ unsigned long long _BLOOM_FILTER_MASK64[1];

__constant__ unsigned int _USE_BLOOM_FILTER[1];

__constant__ unsigned int _BASE58_PREFIX_MIN[MAX_BASE58_PREFIX_RANGES][8];
__constant__ unsigned int _BASE58_PREFIX_MAX[MAX_BASE58_PREFIX_RANGES][8];
__constant__ unsigned int _BASE58_PREFIX_COUNT[1];
__constant__ unsigned int _BASE58_PREFIX_BUCKET_START[256];
__constant__ unsigned int _BASE58_PREFIX_BUCKET_END[256];

static unsigned int swp(unsigned int x)
{
	return (x << 24) | ((x << 8) & 0x00ff0000) | ((x >> 8) & 0x0000ff00) | (x >> 24);
}

static void undoRMD160FinalRound(const unsigned int hIn[5], unsigned int hOut[5])
{
	unsigned int iv[5] = {
		0x67452301,
		0xefcdab89,
		0x98badcfe,
		0x10325476,
		0xc3d2e1f0
	};

	for (int i = 0; i < 5; i++) {
		hOut[i] = swp(hIn[i]) - iv[(i + 1) % 5];
	}
}

/**
Copies the target hashes to constant memory
*/
cudaError_t CudaHashLookup::setTargetConstantMemory(const std::vector<struct hash160>& targets)
{
	size_t count = targets.size();

	for (size_t i = 0; i < count; i++) {
		unsigned int h[5];

		undoRMD160FinalRound(targets[i].h, h);

		cudaError_t err = cudaMemcpyToSymbol(_TARGET_HASH, h, sizeof(unsigned int) * 5, i * sizeof(unsigned int) * 5);

		if (err) {
			return err;
		}
	}

	cudaError_t err = cudaMemcpyToSymbol(_NUM_TARGET_HASHES_OR_XPOINTS, &count, sizeof(unsigned int));
	if (err) {
		return err;
	}

	unsigned int useBloomFilter = 0;

	err = cudaMemcpyToSymbol(_USE_BLOOM_FILTER, &useBloomFilter, sizeof(bool));
	if (err) {
		return err;
	}

	return cudaSuccess;
}

/**
Copies the target xpoints to constant memory
*/
cudaError_t CudaHashLookup::setTargetConstantMemory(const std::vector<struct xpoint>& targets)
{
	size_t count = targets.size();

	for (size_t i = 0; i < count; i++) {

		cudaError_t err = cudaMemcpyToSymbol(_TARGET_XPOINT, targets[i].p, sizeof(unsigned int) * 8, i * sizeof(unsigned int) * 8);

		if (err) {
			return err;
		}
	}

	cudaError_t err = cudaMemcpyToSymbol(_NUM_TARGET_HASHES_OR_XPOINTS, &count, sizeof(unsigned int));
	if (err) {
		return err;
	}

	unsigned int useBloomFilter = 0;

	err = cudaMemcpyToSymbol(_USE_BLOOM_FILTER, &useBloomFilter, sizeof(bool));
	if (err) {
		return err;
	}

	return cudaSuccess;
}


/**
Returns the optimal bloom filter size in bits given the probability of false-positives and the
number of hash functions
*/
unsigned int CudaHashLookup::getOptimalBloomFilterBits(double p, size_t n)
{
	double m = 3.6 * ceil((n * log(p)) / log(1 / pow(2, log(2))));

	return (unsigned int)ceil(log(m) / log(2));
}

void CudaHashLookup::initializeBloomFilter(const std::vector<struct hash160>& targets, unsigned int* filter, unsigned int mask)
{
	// Use the low 16 bits of each word in the hash as the index into the bloom filter
	for (unsigned int i = 0; i < targets.size(); i++) {

		unsigned int h[5];

		undoRMD160FinalRound(targets[i].h, h);

		for (int j = 0; j < 5; j++) {
			unsigned int idx = h[j] & mask;

			filter[idx / 32] |= (0x01 << (idx % 32));
		}

	}
}

void CudaHashLookup::initializeBloomFilter(const std::vector<struct xpoint>& targets, unsigned int* filter, unsigned int mask)
{
	// Use the low 16 bits of each word in the xpoint as the index into the bloom filter
	for (unsigned int i = 0; i < targets.size(); i++) {

		for (int j = 0; j < 8; j++) {
			unsigned int idx = targets[i].p[j] & mask;

			filter[idx / 32] |= (0x01 << (idx % 32));
		}

	}
}

void CudaHashLookup::initializeBloomFilter64(const std::vector<struct hash160>& targets, unsigned int* filter, unsigned long long mask)
{
	for (unsigned int k = 0; k < targets.size(); k++) {

		unsigned int hash[5];

		unsigned long long idx[5];

		undoRMD160FinalRound(targets[k].h, hash);

		idx[0] = ((unsigned long long)hash[0] << 32 | hash[1]) & mask;
		idx[1] = ((unsigned long long)hash[2] << 32 | hash[3]) & mask;
		idx[2] = ((unsigned long long)(hash[0] ^ hash[1]) << 32 | (hash[1] ^ hash[2])) & mask;
		idx[3] = ((unsigned long long)(hash[2] ^ hash[3]) << 32 | (hash[3] ^ hash[4])) & mask;
		idx[4] = ((unsigned long long)(hash[0] ^ hash[3]) << 32 | (hash[1] ^ hash[3])) & mask;

		for (int i = 0; i < 5; i++) {

			filter[idx[i] / 32] |= (0x01 << (idx[i] % 32));
		}
	}
}

void CudaHashLookup::initializeBloomFilter64(const std::vector<struct xpoint>& targets, unsigned int* filter, unsigned long long mask)
{
	for (unsigned int k = 0; k < targets.size(); k++) {

		//unsigned int hash[5];

		unsigned long long idx[8];

		//undoRMD160FinalRound(targets[k].h, hash);

		idx[0] = ((unsigned long long)targets[k].p[0] << 32 | targets[k].p[1]) & mask;
		idx[1] = ((unsigned long long)targets[k].p[2] << 32 | targets[k].p[3]) & mask;
		idx[2] = ((unsigned long long)(targets[k].p[0] ^ targets[k].p[1]) << 32 | (targets[k].p[1] ^ targets[k].p[2])) & mask;
		idx[3] = ((unsigned long long)(targets[k].p[2] ^ targets[k].p[3]) << 32 | (targets[k].p[3] ^ targets[k].p[4])) & mask;
		idx[4] = ((unsigned long long)(targets[k].p[0] ^ targets[k].p[3]) << 32 | (targets[k].p[1] ^ targets[k].p[3])) & mask;

		idx[5] = ((unsigned long long)(targets[k].p[3] ^ targets[k].p[4]) << 32 | (targets[k].p[4] ^ targets[k].p[5])) & mask;
		idx[6] = ((unsigned long long)(targets[k].p[5] ^ targets[k].p[6]) << 32 | (targets[k].p[6] ^ targets[k].p[7])) & mask;
		idx[7] = ((unsigned long long)(targets[k].p[3] ^ targets[k].p[6]) << 32 | (targets[k].p[4] ^ targets[k].p[6])) & mask;

		for (int i = 0; i < 8; i++) {

			filter[idx[i] / 32] |= (0x01 << (idx[i] % 32));
		}
	}
}


/**
Populates the bloom filter with the target hashes
*/
cudaError_t CudaHashLookup::setTargetBloomFilter(const std::vector<struct hash160>& targets)
{
	unsigned int bloomFilterBits = getOptimalBloomFilterBits(1.0e-9, targets.size());

	unsigned long long bloomFilterSizeWords = (unsigned long long)1 << (bloomFilterBits - 5);
	unsigned long long bloomFilterBytes = (unsigned long long)1 << (bloomFilterBits - 3);
	unsigned long long bloomFilterMask = (((unsigned long long)1 << bloomFilterBits) - 1);

	Logger::log(LogLevel::Info, "Allocating bloom filter (" + util::format("%.1f", (double)bloomFilterBytes / (double)(1024 * 1024)) + "MB)");

	unsigned int* filter = NULL;

	try {
		filter = new unsigned int[bloomFilterSizeWords];
	}
	catch (std::bad_alloc) {
		Logger::log(LogLevel::Error, "Out of system memory");

		return cudaErrorMemoryAllocation;
	}

	cudaError_t err = cudaMalloc(&_bloomFilterPtr, bloomFilterBytes);

	if (err) {
		Logger::log(LogLevel::Error, "Device error: " + std::string(cudaGetErrorString(err)));
		delete[] filter;
		return err;
	}

	memset(filter, 0, sizeof(unsigned int) * bloomFilterSizeWords);
	if (bloomFilterBits > 32) {
		initializeBloomFilter64(targets, filter, bloomFilterMask);
	}
	else {
		initializeBloomFilter(targets, filter, (unsigned int)bloomFilterMask);
	}

	// Copy to device
	err = cudaMemcpy(_bloomFilterPtr, filter, sizeof(unsigned int) * bloomFilterSizeWords, cudaMemcpyHostToDevice);
	if (err) {
		cudaFree(_bloomFilterPtr);
		_bloomFilterPtr = NULL;
		delete[] filter;
		return err;
	}

	// Copy device memory pointer to constant memory
	err = cudaMemcpyToSymbol(_BLOOM_FILTER, &_bloomFilterPtr, sizeof(unsigned int*));
	if (err) {
		cudaFree(_bloomFilterPtr);
		_bloomFilterPtr = NULL;
		delete[] filter;
		return err;
	}

	// Copy device memory pointer to constant memory
	if (bloomFilterBits <= 32) {
		err = cudaMemcpyToSymbol(
			_BLOOM_FILTER_MASK,
			&bloomFilterMask,
			sizeof(unsigned int)
		);
		if (err) {
			cudaFree(_bloomFilterPtr);
			_bloomFilterPtr = NULL;
			delete[] filter;
			return err;
		}
	}
	else {
		err = cudaMemcpyToSymbol(
			_BLOOM_FILTER_MASK64,
			&bloomFilterMask,
			sizeof(unsigned long long)
		);
		if (err) {
			cudaFree(_bloomFilterPtr);
			_bloomFilterPtr = NULL;
			delete[] filter;
			return err;
		}
	}

	unsigned int useBloomFilter = bloomFilterBits <= 32 ? 1 : 2;

	err = cudaMemcpyToSymbol(_USE_BLOOM_FILTER, &useBloomFilter, sizeof(unsigned int));

	delete[] filter;

	return err;
}


/**
Populates the bloom filter with the target xpoints
*/
cudaError_t CudaHashLookup::setTargetBloomFilter(const std::vector<struct xpoint>& targets)
{
	unsigned int bloomFilterBits = getOptimalBloomFilterBits(1.0e-10, targets.size());

	unsigned long long bloomFilterSizeWords = (unsigned long long)1 << (bloomFilterBits - 5);
	unsigned long long bloomFilterBytes = (unsigned long long)1 << (bloomFilterBits - 3);
	unsigned long long bloomFilterMask = (((unsigned long long)1 << bloomFilterBits) - 1);

	Logger::log(LogLevel::Info, "Allocating bloom filter (" + util::format("%.1f", (double)bloomFilterBytes / (double)(1024 * 1024)) + "MB)");

	unsigned int* filter = NULL;

	try {
		filter = new unsigned int[bloomFilterSizeWords];
	}
	catch (std::bad_alloc) {
		Logger::log(LogLevel::Error, "Out of system memory");

		return cudaErrorMemoryAllocation;
	}

	cudaError_t err = cudaMalloc(&_bloomFilterPtr, bloomFilterBytes);

	if (err) {
		Logger::log(LogLevel::Error, "Device error: " + std::string(cudaGetErrorString(err)));
		delete[] filter;
		return err;
	}

	memset(filter, 0, sizeof(unsigned int) * bloomFilterSizeWords);
	if (bloomFilterBits > 32) {
		initializeBloomFilter64(targets, filter, bloomFilterMask);
	}
	else {
		initializeBloomFilter(targets, filter, (unsigned int)bloomFilterMask);
	}

	// Copy to device
	err = cudaMemcpy(_bloomFilterPtr, filter, sizeof(unsigned int) * bloomFilterSizeWords, cudaMemcpyHostToDevice);
	if (err) {
		cudaFree(_bloomFilterPtr);
		_bloomFilterPtr = NULL;
		delete[] filter;
		return err;
	}

	// Copy device memory pointer to constant memory
	err = cudaMemcpyToSymbol(_BLOOM_FILTER, &_bloomFilterPtr, sizeof(unsigned int*));
	if (err) {
		cudaFree(_bloomFilterPtr);
		_bloomFilterPtr = NULL;
		delete[] filter;
		return err;
	}

	// Copy device memory pointer to constant memory
	if (bloomFilterBits <= 32) {
		err = cudaMemcpyToSymbol(_BLOOM_FILTER_MASK, &bloomFilterMask, sizeof(unsigned int*));
		if (err) {
			cudaFree(_bloomFilterPtr);
			_bloomFilterPtr = NULL;
			delete[] filter;
			return err;
		}
	}
	else {
		err = cudaMemcpyToSymbol(_BLOOM_FILTER_MASK64, &bloomFilterMask, sizeof(unsigned long long*));
		if (err) {
			cudaFree(_bloomFilterPtr);
			_bloomFilterPtr = NULL;
			delete[] filter;
			return err;
		}
	}

	unsigned int useBloomFilter = bloomFilterBits <= 32 ? 1 : 2;

	err = cudaMemcpyToSymbol(_USE_BLOOM_FILTER, &useBloomFilter, sizeof(unsigned int));

	delete[] filter;

	return err;
}


/**
*Copies the target hashes to either constant memory, or the bloom filter depending
on how many targets there are
*/
cudaError_t CudaHashLookup::setTargets(const std::vector<struct hash160>& targets)
{
	cleanup();

	if (targets.size() <= MAX_TARGETS_CONSTANT_MEM) {
		return setTargetConstantMemory(targets);
	}
	else {
		return setTargetBloomFilter(targets);
	}
}

cudaError_t CudaHashLookup::setTargets(const std::vector<struct xpoint>& targets)
{
	cleanup();

	if (targets.size() <= MAX_TARGETS_CONSTANT_MEM) {
		return setTargetConstantMemory(targets);
	}
	else {
		return setTargetBloomFilter(targets);
	}
}

cudaError_t CudaHashLookup::setPrefixRanges(
	const std::vector<base58PrefixRange>& ranges)
{
 std::vector<base58PrefixRange> sortedRanges = ranges;

	std::sort(sortedRanges.begin(), sortedRanges.end(), [](const base58PrefixRange& a, const base58PrefixRange& b) {
		for (int word = 0; word < 8; word++) {
			if (a.min[word] != b.min[word]) {
				return a.min[word] < b.min[word];
			}
		}
		return false;
	});

	std::vector<base58PrefixRange> mergedRanges;
	for (size_t i = 0; i < sortedRanges.size(); i++) {
		if (mergedRanges.empty()) {
			mergedRanges.push_back(sortedRanges[i]);
			continue;
		}

		base58PrefixRange& current = mergedRanges.back();
		bool overlaps = true;
		for (int word = 0; word < 8; word++) {
			if (sortedRanges[i].min[word] > current.max[word]) {
				overlaps = false;
				break;
			}
			if (sortedRanges[i].min[word] < current.max[word]) {
				break;
			}
		}

		if (overlaps) {
			for (int word = 0; word < 8; word++) {
				if (sortedRanges[i].max[word] > current.max[word]) {
					current.max[word] = sortedRanges[i].max[word];
				}
			}
		}
		else {
			mergedRanges.push_back(sortedRanges[i]);
		}
	}

	if (mergedRanges.size() > MAX_BASE58_PREFIX_RANGES) {
		return cudaErrorInvalidValue;
	}

 std::vector<unsigned int> minimumValues(mergedRanges.size() * 8);
	std::vector<unsigned int> maximumValues(mergedRanges.size() * 8);

    for (size_t i = 0; i < mergedRanges.size(); i++) {
		for (int word = 0; word < 8; word++) {
          minimumValues[i * 8 + word] = mergedRanges[i].min[word];
			maximumValues[i * 8 + word] = mergedRanges[i].max[word];
		}
	}

	unsigned int bucketStart[256];
	unsigned int bucketEnd[256];
	for (int bucket = 0; bucket < 256; bucket++) {
		bucketStart[bucket] = static_cast<unsigned int>(mergedRanges.size());
		bucketEnd[bucket] = static_cast<unsigned int>(mergedRanges.size());

		for (size_t i = 0; i < mergedRanges.size(); i++) {
			unsigned int minimumBucket = mergedRanges[i].min[2] >> 24;
			unsigned int maximumBucket = mergedRanges[i].max[2] >> 24;

			if (minimumBucket <= static_cast<unsigned int>(bucket)
				&& maximumBucket >= static_cast<unsigned int>(bucket)) {
				if (bucketStart[bucket] == mergedRanges.size()) {
					bucketStart[bucket] = static_cast<unsigned int>(i);
				}
				bucketEnd[bucket] = static_cast<unsigned int>(i + 1);
			}
		}
	}

	cudaError_t error = cudaMemcpyToSymbol(
		_BASE58_PREFIX_MIN,
		minimumValues.data(),
		minimumValues.size() * sizeof(unsigned int)
	);

	if (error != cudaSuccess) {
		return error;
	}

	error = cudaMemcpyToSymbol(
		_BASE58_PREFIX_BUCKET_START,
		bucketStart,
		sizeof(bucketStart)
	);
	if (error != cudaSuccess) {
		return error;
	}

	error = cudaMemcpyToSymbol(
		_BASE58_PREFIX_BUCKET_END,
		bucketEnd,
		sizeof(bucketEnd)
	);
	if (error != cudaSuccess) {
		return error;
	}

	error = cudaMemcpyToSymbol(
		_BASE58_PREFIX_MAX,
		maximumValues.data(),
		maximumValues.size() * sizeof(unsigned int)
	);

	if (error != cudaSuccess) {
		return error;
	}

  unsigned int count = static_cast<unsigned int>(mergedRanges.size());

	return cudaMemcpyToSymbol(
		_BASE58_PREFIX_COUNT,
		&count,
		sizeof(count)
	);
}

void CudaHashLookup::cleanup()
{
	if (_bloomFilterPtr != NULL) {
		cudaFree(_bloomFilterPtr);
		_bloomFilterPtr = NULL;
	}
}

__device__ bool checkBloomFilterHash160(const unsigned int hash[5])
{
	bool foundMatch = true;

	unsigned int mask = _BLOOM_FILTER_MASK[0];
	unsigned int* bloomFilter = _BLOOM_FILTER[0];

	for (int i = 0; i < 5; i++) {
		unsigned int idx = hash[i] & mask;

		unsigned int f = bloomFilter[idx / 32];

		if ((f & (0x01 << (idx % 32))) == 0) {
			foundMatch = false;
		}
	}

	return foundMatch;
}

__device__ bool checkBloomFilterXPoint(const unsigned int point[8])
{
	bool foundMatch = true;

	unsigned int mask = _BLOOM_FILTER_MASK[0];
	unsigned int* bloomFilter = _BLOOM_FILTER[0];

	for (int i = 0; i < 8; i++) {
		unsigned int idx = point[i] & mask;

		unsigned int f = bloomFilter[idx / 32];

		if ((f & (0x01 << (idx % 32))) == 0) {
			foundMatch = false;
		}
	}

	return foundMatch;
}

__device__ bool checkBloomFilterHash160_64(const unsigned int hash[5])
{
	bool foundMatch = true;

	unsigned long long mask = _BLOOM_FILTER_MASK64[0];
	unsigned int* bloomFilter = _BLOOM_FILTER[0];
	unsigned long long idx[5];

	idx[0] = ((unsigned long long)hash[0] << 32 | hash[1]) & mask;
	idx[1] = ((unsigned long long)hash[2] << 32 | hash[3]) & mask;
	idx[2] = ((unsigned long long)(hash[0] ^ hash[1]) << 32 | (hash[1] ^ hash[2])) & mask;
	idx[3] = ((unsigned long long)(hash[2] ^ hash[3]) << 32 | (hash[3] ^ hash[4])) & mask;
	idx[4] = ((unsigned long long)(hash[0] ^ hash[3]) << 32 | (hash[1] ^ hash[3])) & mask;

	for (int i = 0; i < 5; i++) {
		unsigned int f = bloomFilter[idx[i] / 32];

		if ((f & (0x01 << (idx[i] % 32))) == 0) {
			foundMatch = false;
		}
	}

	return foundMatch;
}

__device__ bool checkBloomFilterXPoint_64(const unsigned int point[8])
{
	bool foundMatch = true;

	unsigned long long mask = _BLOOM_FILTER_MASK64[0];
	unsigned int* bloomFilter = _BLOOM_FILTER[0];
	unsigned long long idx[8];

	idx[0] = ((unsigned long long)point[0] << 32 | point[1]) & mask;
	idx[1] = ((unsigned long long)point[2] << 32 | point[3]) & mask;
	idx[2] = ((unsigned long long)(point[0] ^ point[1]) << 32 | (point[1] ^ point[2])) & mask;
	idx[3] = ((unsigned long long)(point[2] ^ point[3]) << 32 | (point[3] ^ point[4])) & mask;
	idx[4] = ((unsigned long long)(point[0] ^ point[3]) << 32 | (point[1] ^ point[3])) & mask;

	idx[5] = ((unsigned long long)(point[3] ^ point[4]) << 32 | (point[4] ^ point[5])) & mask;
	idx[6] = ((unsigned long long)(point[5] ^ point[6]) << 32 | (point[6] ^ point[7])) & mask;
	idx[7] = ((unsigned long long)(point[3] ^ point[6]) << 32 | (point[4] ^ point[6])) & mask;

	for (int i = 0; i < 8; i++) {
		unsigned int f = bloomFilter[idx[i] / 32];

		if ((f & (0x01 << (idx[i] % 32))) == 0) {
			foundMatch = false;
		}
	}

	return foundMatch;
}

__device__ bool checkHash(const unsigned int hash[5])
{
	bool foundMatch = false;

	if (*_USE_BLOOM_FILTER == 1) {
		return checkBloomFilterHash160(hash);
	}
	else if (*_USE_BLOOM_FILTER == 2) {
		return checkBloomFilterHash160_64(hash);
	}
	else {
		for (int j = 0; j < *_NUM_TARGET_HASHES_OR_XPOINTS; j++) {
			bool equal = true;
			for (int i = 0; i < 5; i++) {
				equal &= (hash[i] == _TARGET_HASH[j][i]);
			}

			foundMatch |= equal;
			//foundMatch = matchHash160(hash, _TARGET_HASH[j]);
		}
	}

	return foundMatch;
}

__device__ bool checkXPoint(const unsigned int point[8])
{
	bool foundMatch = false;

	if (*_USE_BLOOM_FILTER == 1) {
		return checkBloomFilterXPoint(point);
	}
	else if (*_USE_BLOOM_FILTER == 2) {
		return checkBloomFilterXPoint_64(point);
	}
	else {
		for (int j = 0; j < *_NUM_TARGET_HASHES_OR_XPOINTS; j++) {
			bool equal = true;
			for (int i = 0; i < 8; i++) {
				equal &= (point[i] == _TARGET_XPOINT[j][i]);
			}

			foundMatch |= equal;
			//foundMatch = matchHash160(hash, _TARGET_HASH[j]);
		}
	}

	return foundMatch;
}

__device__ bool isBase58PrefixValueAtLeast(
	const unsigned int value[8],
	const unsigned int minimum[8])
{
	for (int i = 0; i < 8; i++) {
		if (value[i] > minimum[i]) {
			return true;
		}

		if (value[i] < minimum[i]) {
			return false;
		}
	}

	return true;
}

__device__ bool isBase58PrefixValueAtMost(
	const unsigned int value[8],
	const unsigned int maximum[8])
{
	for (int i = 0; i < 8; i++) {
		if (value[i] < maximum[i]) {
			return true;
		}

		if (value[i] > maximum[i]) {
			return false;
		}
	}

	return true;
}

__device__ bool checkBase58Prefix(const unsigned int addressValue[8])
{
   unsigned int bucket = addressValue[2] >> 24;
	unsigned int start = _BASE58_PREFIX_BUCKET_START[bucket];
	unsigned int end = _BASE58_PREFIX_BUCKET_END[bucket];

  for (unsigned int i = start; i < end; i++) {
		if (isBase58PrefixValueAtLeast(
			addressValue,
			_BASE58_PREFIX_MIN[i])
			&& isBase58PrefixValueAtMost(
				addressValue,
				_BASE58_PREFIX_MAX[i])) {
			return true;
		}
	}

	return false;
}

__device__ bool hasBase58PrefixRanges()
{
	return _BASE58_PREFIX_COUNT[0] != 0;
}

__device__ bool couldMatchBase58Prefix(const unsigned int addressValue[8])
{
   unsigned int bucket = addressValue[2] >> 24;
	unsigned int start = _BASE58_PREFIX_BUCKET_START[bucket];
	unsigned int end = _BASE58_PREFIX_BUCKET_END[bucket];

  for (unsigned int i = start; i < end; i++) {
		bool atLeastMinimum = true;
		bool atMostMaximum = true;

		for (int word = 0; word < 7; word++) {
			if (addressValue[word] > _BASE58_PREFIX_MIN[i][word]) {
				break;
			}
			if (addressValue[word] < _BASE58_PREFIX_MIN[i][word]) {
				atLeastMinimum = false;
				break;
			}
		}

		for (int word = 0; word < 7; word++) {
			if (addressValue[word] < _BASE58_PREFIX_MAX[i][word]) {
				break;
			}
			if (addressValue[word] > _BASE58_PREFIX_MAX[i][word]) {
				atMostMaximum = false;
				break;
			}
		}

		if (atLeastMinimum && atMostMaximum) {
			return true;
		}
	}

	return false;
}

