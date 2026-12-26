#ifndef _ADDRESS_LOOKUP_CUH
#define _ADDRESS_LOOKUP_CUH

__device__ bool checkHash(const unsigned int hash[5]);

__device__ bool checkXPoint(const unsigned int point[8]);

__device__ bool checkBase58Prefix(const unsigned int addressValue[8]);

__device__ bool hasBase58PrefixRanges();

__device__ bool couldMatchBase58Prefix(const unsigned int addressValue[8]);

#endif