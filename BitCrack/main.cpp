#include <stdio.h>
#include <fstream>
#include <iostream>
#include <regex>
#include <map>
#include "KeyFinder/KeyFinder.h"
#include "AddrUtil/AddressUtil.h"
#include "Util/util.h"
#include "Secp256k1/secp256k1.h"
#include "CmdParse/CmdParse.h"
#include "Logger/Logger.h"
#include "KeyFinder/ConfigFile.h"
#include "KeyFinder/DeviceManager.h"

#include "CudaDevice/CudaKeySearchDevice.h"

#define RESET       "\033[0m"
#define BG_RED      "\033[41m"
#define BG_GREEN    "\033[42m"
#define BG_MAGENTA  "\033[45m"
#define RELEASE "1.02"

// ==================== Predefined Puzzle Addresses ====================
std::map<std::string, int> puzzle_map = {

	{"1BgGZ9tcN4rm9KBzDn7KprQz87SZ26SAMH", 1},
	{"1CUNEBjYrCn2y1SdiUMohaKUi4wpP326Lb", 2},
	{"19ZewH8Kk1PDbSNdJ97FP4EiCjTRaZMZQA", 3},
	{"1EhqbyUMvvs7BfL8goY6qcPbD6YKfPqb7e", 4},
	{"1E6NuFjCi27W5zoXg8TRdcSRq84zJeBW3k", 5},
	{"1PitScNLyp2HCygzadCh7FveTnfmpPbfp8", 6},
	{"1McVt1vMtCC7yn5b9wgX1833yCcLXzueeC", 7},
	{"1M92tSqNmQLYw33fuBvjmeadirh1ysMBxK", 8},
	{"1CQFwcjw1dwhtkVWBttNLDtqL7ivBonGPV", 9},
	{"1LeBZP5QCwwgXRtmVUvTVrraqPUokyLHqe", 10},
	{"1PgQVLmst3Z314JrQn5TNiys8Hc38TcXJu", 11},
	{"1DBaumZxUkM4qMQRt2LVWyFJq5kDtSZQot", 12},
	{"1Pie8JkxBT6MGPz9Nvi3fsPkr2D8q3GBc1", 13},
	{"1ErZWg5cFCe4Vw5BzgfzB74VNLaXEiEkhk", 14},
	{"1QCbW9HWnwQWiQqVo5exhAnmfqKRrCRsvW", 15},
	{"1BDyrQ6WoF8VN3g9SAS1iKZcPzFfnDVieY", 16},
	{"1HduPEXZRdG26SUT5Yk83mLkPyjnZuJ7Bm", 17},
	{"1GnNTmTVLZiqQfLbAdp9DVdicEnB5GoERE", 18},
	{"1NWmZRpHH4XSPwsW6dsS3nrNWfL1yrJj4w", 19},
	{"1HsMJxNiV7TLxmoF6uJNkydxPFDog4NQum", 20},
	{"14oFNXucftsHiUMY8uctg6N487riuyXs4h", 21},
	{"1CfZWK1QTQE3eS9qn61dQjV89KDjZzfNcv", 22},
	{"1L2GM8eE7mJWLdo3HZS6su1832NX2txaac", 23},
	{"1rSnXMr63jdCuegJFuidJqWxUPV7AtUf7", 24},
	{"15JhYXn6Mx3oF4Y7PcTAv2wVVAuCFFQNiP", 25},
	{"1JVnST957hGztonaWK6FougdtjxzHzRMMg", 26},
	{"128z5d7nN7PkCuX5qoA4Ys6pmxUYnEy86k", 27},
	{"12jbtzBb54r97TCwW3G1gCFoumpckRAPdY", 28},
	{"19EEC52krRUK1RkUAEZmQdjTyHT7Gp1TYT", 29},
	{"1LHtnpd8nU5VHEMkG2TMYYNUjjLc992bps", 30},
	{"1LhE6sCTuGae42Axu1L1ZB7L96yi9irEBE", 31},
	{"1FRoHA9xewq7DjrZ1psWJVeTer8gHRqEvR", 32},
	{"187swFMjz1G54ycVU56B7jZFHFTNVQFDiu", 33},
	{"1PWABE7oUahG2AFFQhhvViQovnCr4rEv7Q", 34},
	{"1PWCx5fovoEaoBowAvF5k91m2Xat9bMgwb", 35},
	{"1Be2UF9NLfyLFbtm3TCbmuocc9N1Kduci1", 36},
	{"14iXhn8bGajVWegZHJ18vJLHhntcpL4dex", 37},
	{"1HBtApAFA9B2YZw3G2YKSMCtb3dVnjuNe2", 38},
	{"122AJhKLEfkFBaGAd84pLp1kfE7xK3GdT8", 39},
	{"1EeAxcprB2PpCnr34VfZdFrkUWuxyiNEFv", 40},
	{"1L5sU9qvJeuwQUdt4y1eiLmquFxKjtHr3E", 41},
	{"1E32GPWgDyeyQac4aJxm9HVoLrrEYPnM4N", 42},
	{"1PiFuqGpG8yGM5v6rNHWS3TjsG6awgEGA1", 43},
	{"1CkR2uS7LmFwc3T2jV8C1BhWb5mQaoxedF", 44},
	{"1NtiLNGegHWE3Mp9g2JPkgx6wUg4TW7bbk", 45},
	{"1F3JRMWudBaj48EhwcHDdpeuy2jwACNxjP", 46},
	{"1Pd8VvT49sHKsmqrQiP61RsVwmXCZ6ay7Z", 47},
	{"1DFYhaB2J9q1LLZJWKTnscPWos9VBqDHzv", 48},
	{"12CiUhYVTTH33w3SPUBqcpMoqnApAV4WCF", 49},
	{"1MEzite4ReNuWaL5Ds17ePKt2dCxWEofwk", 50},
	{"1NpnQyZ7x24ud82b7WiRNvPm6N8bqGQnaS", 51},
	{"15z9c9sVpu6fwNiK7dMAFgMYSK4GqsGZim", 52},
	{"15K1YKJMiJ4fpesTVUcByoz334rHmknxmT", 53},
	{"1KYUv7nSvXx4642TKeuC2SNdTk326uUpFy", 54},
	{"1LzhS3k3e9Ub8i2W1V8xQFdB8n2MYCHPCa", 55},
	{"17aPYR1m6pVAacXg1PTDDU7XafvK1dxvhi", 56},
	{"15c9mPGLku1HuW9LRtBf4jcHVpBUt8txKz", 57},
	{"1Dn8NF8qDyyfHMktmuoQLGyjWmZXgvosXf", 58},
	{"1HAX2n9Uruu9YDt4cqRgYcvtGvZj1rbUyt", 59},
	{"1Kn5h2qpgw9mWE5jKpk8PP4qvvJ1QVy8su", 60},
	{"1AVJKwzs9AskraJLGHAZPiaZcrpDr1U6AB", 61},
	{"1Me6EfpwZK5kQziBwBfvLiHjaPGxCKLoJi", 62},
	{"1NpYjtLira16LfGbGwZJ5JbDPh3ai9bjf4", 63},
	{"16jY7qLJnxb7CHZyqBP8qca9d51gAjyXQN", 64},
	{"18ZMbwUFLMHoZBbfpCjUJQTCMCbktshgpe", 65},
	{"13zb1hQbWVsc2S7ZTZnP2G4undNNpdh5so", 66},
	{"1BY8GQbnueYofwSuFAT3USAhGjPrkxDdW9", 67},
	{"1MVDYgVaSN6iKKEsbzRUAYFrYJadLYZvvZ", 68},
	{"19vkiEajfhuZ8bs8Zu2jgmC6oqZbWqhxhG", 69},
	{"19YZECXj3SxEZMoUeJ1yiPsw8xANe7M7QR", 70},
	{"1PWo3JeB9jrGwfHDNpdGK54CRas7fsVzXU", 71},
	{"1JTK7s9YVYywfm5XUH7RNhHJH1LshCaRFR", 72},
	{"12VVRNPi4SJqUTsp6FmqDqY5sGosDtysn4", 73},
	{"1FWGcVDK3JGzCC3WtkYetULPszMaK2Jksv", 74},
	{"1J36UjUByGroXcCvmj13U6uwaVv9caEeAt", 75},
	{"1DJh2eHFYQfACPmrvpyWc8MSTYKh7w9eRF", 76},
	{"1Bxk4CQdqL9p22JEtDfdXMsng1XacifUtE", 77},
	{"15qF6X51huDjqTmF9BJgxXdt1xcj46Jmhb", 78},
	{"1ARk8HWJMn8js8tQmGUJeQHjSE7KRkn2t8", 79},
	{"1BCf6rHUW6m3iH2ptsvnjgLruAiPQQepLe", 80},
	{"15qsCm78whspNQFydGJQk5rexzxTQopnHZ", 81},
	{"13zYrYhhJxp6Ui1VV7pqa5WDhNWM45ARAC", 82},
	{"14MdEb4eFcT3MVG5sPFG4jGLuHJSnt1Dk2", 83},
	{"1CMq3SvFcVEcpLMuuH8PUcNiqsK1oicG2D", 84},
	{"1Kh22PvXERd2xpTQk3ur6pPEqFeckCJfAr", 85},
	{"1K3x5L6G57Y494fDqBfrojD28UJv4s5JcK", 86},
	{"1PxH3K1Shdjb7gSEoTX7UPDZ6SH4qGPrvq", 87},
	{"16AbnZjZZipwHMkYKBSfswGWKDmXHjEpSf", 88},
	{"19QciEHbGVNY4hrhfKXmcBBCrJSBZ6TaVt", 89},
	{"1L12FHH2FHjvTviyanuiFVfmzCy46RRATU", 90},
	{"1EzVHtmbN4fs4MiNk3ppEnKKhsmXYJ4s74", 91},
	{"1AE8NzzgKE7Yhz7BWtAcAAxiFMbPo82NB5", 92},
	{"17Q7tuG2JwFFU9rXVj3uZqRtioH3mx2Jad", 93},
	{"1K6xGMUbs6ZTXBnhw1pippqwK6wjBWtNpL", 94},
	{"19eVSDuizydXxhohGh8Ki9WY9KsHdSwoQC", 95},
	{"15ANYzzCp5BFHcCnVFzXqyibpzgPLWaD8b", 96},
	{"18ywPwj39nGjqBrQJSzZVq2izR12MDpDr8", 97},
	{"1CaBVPrwUxbQYYswu32w7Mj4HR4maNoJSX", 98},
	{"1JWnE6p6UN7ZJBN7TtcbNDoRcjFtuDWoNL", 99},
	{"1KCgMv8fo2TPBpddVi9jqmMmcne9uSNJ5F", 100},
	{"1CKCVdbDJasYmhswB6HKZHEAnNaDpK7W4n", 101},
	{"1PXv28YxmYMaB8zxrKeZBW8dt2HK7RkRPX", 102},
	{"1AcAmB6jmtU6AiEcXkmiNE9TNVPsj9DULf", 103},
	{"1EQJvpsmhazYCcKX5Au6AZmZKRnzarMVZu", 104},
	{"1CMjscKB3QW7SDyQ4c3C3DEUHiHRhiZVib", 105},
	{"18KsfuHuzQaBTNLASyj15hy4LuqPUo1FNB", 106},
	{"15EJFC5ZTs9nhsdvSUeBXjLAuYq3SWaxTc", 107},
	{"1HB1iKUqeffnVsvQsbpC6dNi1XKbyNuqao", 108},
	{"1GvgAXVCbA8FBjXfWiAms4ytFeJcKsoyhL", 109},
	{"12JzYkkN76xkwvcPT6AWKZtGX6w2LAgsJg", 110},
	{"1824ZJQ7nKJ9QFTRBqn7z7dHV5EGpzUpH3", 111},
	{"18A7NA9FTsnJxWgkoFfPAFbQzuQxpRtCos", 112},
	{"1NeGn21dUDDeqFQ63xb2SpgUuXuBLA4WT4", 113},
	{"174SNxfqpdMGYy5YQcfLbSTK3MRNZEePoy", 114},
	{"1NLbHuJebVwUZ1XqDjsAyfTRUPwDQbemfv", 115},
	{"1MnJ6hdhvK37VLmqcdEwqC3iFxyWH2PHUV", 116},
	{"1KNRfGWw7Q9Rmwsc6NT5zsdvEb9M2Wkj5Z", 117},
	{"1PJZPzvGX19a7twf5HyD2VvNiPdHLzm9F6", 118},
	{"1GuBBhf61rnvRe4K8zu8vdQB3kHzwFqSy7", 119},
	{"17s2b9ksz5y7abUm92cHwG8jEPCzK3dLnT", 120},
	{"1GDSuiThEV64c166LUFC9uDcVdGjqkxKyh", 121},
	{"1Me3ASYt5JCTAK2XaC32RMeH34PdprrfDx", 122},
	{"1CdufMQL892A69KXgv6UNBD17ywWqYpKut", 123},
	{"1BkkGsX9ZM6iwL3zbqs7HWBV7SvosR6m8N", 124},
	{"1PXAyUB8ZoH3WD8n5zoAthYjN15yN5CVq5", 125},
	{"1AWCLZAjKbV1P7AHvaPNCKiB7ZWVDMxFiz", 126},
	{"1G6EFyBRU86sThN3SSt3GrHu1sA7w7nzi4", 127},
	{"1MZ2L1gFrCtkkn6DnTT2e4PFUTHw9gNwaj", 128},
	{"1Hz3uv3nNZzBVMXLGadCucgjiCs5W9vaGz", 129},
	{"1Fo65aKq8s8iquMt6weF1rku1moWVEd5Ua", 130},
	{"16zRPnT8znwq42q7XeMkZUhb1bKqgRogyy", 131},
	{"1KrU4dHE5WrW8rhWDsTRjR21r8t3dsrS3R", 132},
	{"17uDfp5r4n441xkgLFmhNoSW1KWp6xVLD", 133},
	{"13A3JrvXmvg5w9XGvyyR4JEJqiLz8ZySY3", 134},
	{"16RGFo6hjq9ym6Pj7N5H7L1NR1rVPJyw2v", 135},
	{"1UDHPdovvR985NrWSkdWQDEQ1xuRiTALq", 136},
	{"15nf31J46iLuK1ZkTnqHo7WgN5cARFK3RA", 137},
	{"1Ab4vzG6wEQBDNQM1B2bvUz4fqXXdFk2WT", 138},
	{"1Fz63c775VV9fNyj25d9Xfw3YHE6sKCxbt", 139},
	{"1QKBaU6WAeycb3DbKbLBkX7vJiaS8r42Xo", 140},
	{"1CD91Vm97mLQvXhrnoMChhJx4TP9MaQkJo", 141},
	{"15MnK2jXPqTMURX4xC3h4mAZxyCcaWWEDD", 142},
	{"13N66gCzWWHEZBxhVxG18P8wyjEWF9Yoi1", 143},
	{"1NevxKDYuDcCh1ZMMi6ftmWwGrZKC6j7Ux", 144},
	{"19GpszRNUej5yYqxXoLnbZWKew3KdVLkXg", 145},
	{"1M7ipcdYHey2Y5RZM34MBbpugghmjaV89P", 146},
	{"18aNhurEAJsw6BAgtANpexk5ob1aGTwSeL", 147},
	{"1FwZXt6EpRT7Fkndzv6K4b4DFoT4trbMrV", 148},
	{"1CXvTzR6qv8wJ7eprzUKeWxyGcHwDYP1i2", 149},
	{"1MUJSJYtGPVGkBCTqGspnxyHahpt5Te8jy", 150},
	{"13Q84TNNvgcL3HJiqQPvyBb9m4hxjS3jkV", 151},
	{"1LuUHyrQr8PKSvbcY1v1PiuGuqFjWpDumN", 152},
	{"18192XpzzdDi2K11QVHR7td2HcPS6Qs5vg", 153},
	{"1NgVmsCCJaKLzGyKLFJfVequnFW9ZvnMLN", 154},
	{"1AoeP37TmHdFh8uN72fu9AqgtLrUwcv2wJ", 155},
	{"1FTpAbQa4h8trvhQXjXnmNhqdiGBd1oraE", 156},
	{"14JHoRAdmJg3XR4RjMDh6Wed6ft6hzbQe9", 157},
	{"19z6waranEf8CcP8FqNgdwUe1QRxvUNKBG", 158},
	{"14u4nA5sugaswb6SZgn5av2vuChdMnD9E5", 159},
	{"1NBC8uXJy1GiJ6drkiZa1WuKn51ps7EPTv", 160},
	{"1JkqBQcC4tHcb1JfdCH6nrWYwTPGznHANh", 161},
	{"17DTUTXUcUYEgrr5GhivxYei4Lrs1xMnS2", 162},
	{"1H6e7SLxv6ZUbuAaZpeUdVNfh3cKBWJRmx", 163},
	{"1LjQKurNtEDgMdqeCoWRFhHp1FPnLU77Q4", 164},
	{"1F7ZjibYug9bLW3YvkkwBZLrhfLtNjgYrX", 165},
	{"12BtvPaamiBCpXmoDrsCxAa1b6hMRnASZ4", 166},
	{"1AvLwGpkwTZH4qiwy1L4v6TuWXLMNrATN5", 167},
	{"1PojqbbzJHnn1X2mv6DCECNLUaD2nMssDp", 168},
	{"1G3uazv67BcKRmPFvgvX4ijBTa2898cvCm", 169},
	{"1EW9W5sGdxVDxAtjRbCjgkZNtPH8ZzikeP", 170},
	{"17zzMMnj5h8StLhnrXpw8iBP21uujNC4Ap", 171},
	{"15LJKhwQJ7dYMBZX1mktskZqxX1aUCibkr", 172},
	{"1Mkodin3C3drVaV9JNk1o3i4n4gVGe9GVx", 173},
	{"1C6dHU1gQtVUXZmeXQuQc3EgDJbiLbxFZJ", 174},
	{"1DxZJy7AkqLVAQ5rtSUKfrR3yPE5u5ygk6", 175},
	{"1NcytLwdqJa8DsQPa9NwkxJTQcx1rZy85A", 176},
	{"163vG9mKmAsrvmq42MBDPjf9axZyEgBc9R", 177},
	{"12ATwA5VvoPDinSymcQpCAXPLApAVLN24z", 178},
	{"12fXbBE7kTfqYk8dYyU9bw7XfKVwEqXnzg", 179},
	{"1EkYsB1C7deWxiVUULeZpr42AdYWhv4PEX", 180},
	{"1MPQyhXBT2FpUMCiv5YX3yacKvmc9P5x6S", 181},
	{"1GZyxmpgtRJNaW1zEhPAa81xZDEJSdwbbZ", 182},
	{"12E2HWQVHzuGKAQVvPUkHWwibAJfnmcHW1", 183},
	{"14J1fXY2E3fbxjp1zpfqRhk5BNQ4pb97Rs", 184},
	{"1HqHHuFzZhtTtyGbAWCS49qGnCBSEhBSFT", 185},
	{"1BJXBDt4e1uaorXPototucUGNRme57nAqt", 186},
	{"19ct7Egfi5j6jSefj8X4d5eXJQUmyhtXjC", 187},
	{"1DyWSY1dA3wyjo4eMuQCPfrm3dV96xDDSU", 188},
	{"1PiLrDyeXtncnsvcVAGGcNnpzQVRCG3fwS", 189},
	{"1HUoYzoEn2a4WxKvnYYbnR9GKrVqAfq7oY", 190},
	{"19vnME8b28SzJDuEFNShAG5JCR63V1zzV", 191},
	{"1GWTEv76C8cusq4h5gV3rLjeFhBkGBHSKg", 192},
	{"1NHh2fQDm7KyBs8HRFkVtHgMzkmufk6mNW", 193},
	{"1oW8VFRNVKhbzzq8NWNutDYDzv1CzAHAj", 194},
	{"16q15tpaHQFUENUmRPLgiidCMWLcDpVEgs", 195},
	{"1AH4d8Bss6eFyugZaN2qPXMBH69T946dSK", 196},
	{"12gDPuHvZBh6FSjyhHhyDDkM38Y2wyDGQt", 197},
	{"12jFRwZFUrxUTtuyVzw9FNJsJa7mjBgfca", 198},
	{"1BNkFNU3eJz8jDfTkTwe7XmF18BfQwfqW7", 199},
	{"1DEDEKJVEmXvEqwg3wbq8c1ZNobo4tNw4h", 200},
	{"1DA2RexqNkbVhzfkmQDHRMfKrdesgyMMdQ", 201},
	{"19Ho5YB6y8qRCdUMxWpXqrm8N4AKAq7ZWS", 202},
	{"1DVWn7PuRBmsdTBKiboBdSREHdAtSoN6BB", 203},
	{"14CMU6qvv55Y7xJdVw64ey5yfUP4BZAjct", 204},
	{"1DHL5NuXPjwDsNnXyzAgZTAMM4aYUc1zFW", 205},
	{"1UwsEPMF1NZTWJAuymsLVJpqetBZ3Q9sJ", 206},
	{"16aELF1f75o464ZhtAZUwbc4ctFQZxS8qi", 207},
	{"15TJ3wPvdviupvKQFm8hLeXSzeMSq7LSJ2", 208},
	{"1JgrGoQbvJS7UnX6j4myiCxo6Q3gyo5Ujk", 209},
	{"14Xm5DjBUQTJCzeGhyrhVsxkK8p35srk1S", 210},
	{"19yhSoza8oK3ioCSydMuAGJs4Mm3FwCTht", 211},
	{"1JXw9i8dEZGH29mUiuKjWXK9L27r2TerLQ", 212},
	{"1CNNth43uiVypxHmZLC8hWZsb7UiP7wSkY", 213},
	{"16ocVeZDpqcvyMvzAH1r2LR75uEzRhkyV2", 214},
	{"15x3tRVyn9SRaxfbFUzqETmCJiz46Vs247", 215},
	{"197K7MdYhnN88gcJouJRxMiSAHHfWuPrXC", 216},
	{"1MDsNYfC4LErgwUDqfQ5BgFJqv5bs4Frkn", 217},
	{"1BDTXmiyyzq9i79RGGTW7cjmYJbxKoV27e", 218},
	{"1EiJ59LPWDezXwfAGFTcoEKdNhvRTriBXy", 219},
	{"1rirV4Y2NxGwKNQNojJhz61jEctni8fvb", 220},
	{"1NxgWntAdMugSNFHEXYizYwk3UjxKPxcDF", 221},
	{"17A75vEkPPVeY9MMMXUY9M2JUHbbNyVAWC", 222},
	{"1NUVBXgX35Uax4fpziV7VGMJyji3mUzZbt", 223},
	{"1F6yxcbDzjumeN77DiABMXzPcvtAdnaoPF", 224},
	{"16YvGEYhAwjf2duwvH8jbFMfVCnY6XiQTq", 225},
	{"1HtbZg9mPjYcMDMDNyXaFjHX5e7ZPUwWAp", 226},
	{"15a9nXpjnQzw2o5kmvGyKzv7anZkYFHwdK", 227},
	{"18zsQK8ezT32qCqgLJQMkhqyKNwpCP3JU3", 228},
	{"1AaBhpTnfCin9nCrai2msXzCHoVmwkAe2N", 229},
	{"13Jtm1mm33Uke7PbmTBYGNZGU7rXUsVs3e", 230},
	{"18aBXRctVrWN9naDGhKrLdZViNfLJfCdbF", 231},
	{"1MEEjd99pkEyCdiqVSCa8Jqjaun7fsEXaG", 232},
	{"1NnefTEeKQQAts37cQHzVx8oPrUu8LWyUK", 233},
	{"1FYbLcutmRbvu4yUeLmC4TES2Q3ChhXYY", 234},
	{"1Pp61TfkztZ9ckpdeUVCzbyA7vMqXAVsdV", 235},
	{"1PytbQzRaf9eTpGax3c6ofKwtbxaLLSNy1", 236},
	{"194bRtNQVRq4xi26UJZYTHexvLXijpzp3e", 237},
	{"1DxBvzRMdvzop21DhnDJv4xJDYFGVtu7KZ", 238},
	{"1QLHLvM6XKwygyWqo2cCPbfbf6woZzGEKH", 239},
	{"1C8Hw6T5jypz92cNFr9Lkx4Xmr4DtP7zGA", 240},
	{"1L7ZNx5gFPvdVPfdgFBnEUgA64woQwopqr", 241},
	{"1EMhTbC4Kp8DYBk5zoLsTqZ2YakhiTgQYh", 242},
	{"19CqmBBJ3H8FjxSSeSjv2Kn1cVQFXMY6AM", 243},
	{"1KMHDrCGho2QuK59UNvfjuiPdDZSgRbneC", 244},
	{"1HzpmnHxpu4tCJ23ZS9TfWCoX8mXfpdHiq", 245},
	{"1LrrNP28PYg1N1z5Uo1gR8cmoPc8h4orBZ", 246},
	{"14D2d3WnHThUxyPhGoj2AabBTxpZcoHy3t", 247},
	{"18oqrdP6uBKsn57gvmWzLuKMAY4ShapiAU", 248},
	{"1Bun4VzuBJ7SUoQn97dinVfDyWAS336Ldg", 249},
	{"1Ruu3JwvGeSmhQV9GzWAnyLCz6g3evmTY", 250},
	{"1M3u4q5Q35qtQPmDHeubVbk7APYi3VVoBX", 251},
	{"1CaTxB3YwmXZkDnTK4rRvq61SRqs48xmui", 252},
	{"1JqRqUPHHcQu2yrr8JZzxSYDx2jbZxEqFj", 253},
	{"1NKkjFvXmovmjwgUujw655n3BbEvnncyza", 254},
	{"17PEUvQmgqPkkvRkMowoR1wRDXYzre4b9Z", 255},
	{"1FMcotmnqqE5M2x9DDX3VfPAPuBWArGisa", 256}
};


typedef struct _RunConfig {
	// startKey is the first key. We store it so that if the --continue
	// option is used, the correct progress is displayed. startKey and
	// nextKey are only equal at the very beginning. nextKey gets saved
	// in the checkpoint file.
	secp256k1::uint256 startKey = 1;
	secp256k1::uint256 nextKey = 1;

	// The last key to be checked
	secp256k1::uint256 endKey = secp256k1::N - 1;
	secp256k1::uint256 range;

	uint64_t statusInterval = 1800;
	uint64_t checkpointInterval = 60000;

	unsigned int threads = 0;
	unsigned int blocks = 0;
	unsigned int pointsPerThread = 0;

	int compression = PointCompressionType::COMPRESSED;
	int searchMode = SearchMode::ADDRESS;


	std::vector<std::string> targets;

	std::string targetsFile = "";

	std::string checkpointFile = "";

	int device = 0;

	std::string resultsFile = "Target_Found.txt";
	std::string prefixResultsFile = "Prefix_Found.txt";

	uint32_t prefixLength = 0;
	std::vector<std::string> prefixTargets;
	std::vector<std::string> prefixTargetAddresses;
	std::vector<base58PrefixRange> prefixRanges;

	uint64_t totalkeys = 0;
	unsigned int elapsed = 0;

	secp256k1::uint256 stride = 1;

	bool randomStride = false;
	bool continueAfterEnd = false;
	uint32_t randomSrtrideBits = 2;

	bool follow = false;
}RunConfig;

static RunConfig _config;

std::vector<DeviceManager::DeviceInfo> _devices;

void writeCheckpoint(secp256k1::uint256 nextKey);

static uint64_t _lastUpdate = 0;
static uint64_t _runningTime = 0;
static uint64_t _startTime = 0;
static unsigned int _lastDisplayedKeyBitRange = 0;

static std::string colorizeMatches(const std::string& derived, const std::string& target)
{
	const char* green = "\x1b[32m";
	const char* reset = "\x1b[0m";
	std::string output;
	size_t minLen = derived.size() < target.size() ? derived.size() : target.size();

	for (size_t i = 0; i < minLen; i++) {
		if (derived[i] == target[i]) {
			output += green;
			output.push_back(derived[i]);
			output += reset;
		}
		else {
			output.push_back(derived[i]);
		}
	}

	if (derived.size() > minLen) {
		output += derived.substr(minLen);
	}

	return output;
}

static unsigned int getDisplayBitRange(secp256k1::uint256 value)
{
   const std::string hex = value.toString(16);
	for (size_t i = 0; i < hex.length(); i++) {
		unsigned int nibble = 0;
		const char c = hex[i];

		if (c >= '0' && c <= '9') {
			nibble = static_cast<unsigned int>(c - '0');
		}
		else if (c >= 'A' && c <= 'F') {
			nibble = static_cast<unsigned int>(c - 'A' + 10);
		}
		else {
			nibble = static_cast<unsigned int>(c - 'a' + 10);
		}

		if (nibble != 0) {
			unsigned int bits = 0;
			while (nibble != 0) {
				bits++;
				nibble >>= 1;
			}

			return static_cast<unsigned int>((hex.length() - i - 1) * 4 + bits);
		}
	}

	return 0;
}


static long double toLongDouble(const secp256k1::uint256& value)
{
	long double result = 0.0L;

	for (int i = 7; i >= 0; i--) {
		result = result * 4294967296.0L + value.v[i];
	}

	return result;
}

// ((input - min) * 100) / (max - min)
double getPercantage(const secp256k1::uint256& val)
{
	const long double value = toLongDouble(val);
	const long double start = toLongDouble(_config.startKey);
	const long double range = toLongDouble(_config.range);

	if (range <= 0.0L) {
		return 0.0;
	}

	return static_cast<double>(((value - start) * 100.0L) / range);
}

/**
* Callback to display the private key
*/
void resultCallback(KeySearchResult info)
{
	std::string matchedTargetAddress;
	if (info.prefixMatch) {
		for (const std::string& targetAddress : _config.prefixTargetAddresses) {
			if (info.address.compare(
				0,
				_config.prefixLength,
				targetAddress,
				0,
				_config.prefixLength) == 0) {
				matchedTargetAddress = targetAddress;
				break;
			}
		}
	}

	printf("\n");

	std::string resultLine;
	if (info.prefixMatch) {
		resultLine = info.address + " "
			+ info.privateKey.toString(16) + " "
			+ matchedTargetAddress;
	}
	else {
		resultLine = info.address + " "
			+ info.privateKey.toString(16) + " "
			+ info.publicKey.toString(info.compressed);
	}

	const std::string& outputFile = info.prefixMatch
		? _config.prefixResultsFile
		: _config.resultsFile;

	if (!outputFile.empty()) {
		if (info.prefixMatch) {
			Logger::log(
				LogLevel::Info,
				std::string(BG_RED)
				+ "!! Keep Trying !! Prefix Found !! Written to '"
				+ outputFile
				+ "'\x1b[0m"
			);
		}
		else {
			Logger::log(
				LogLevel::Info,
				std::string(BG_GREEN)
				+ "!! Congratulations !! Target Found !! Written to '"
				+ outputFile
				+ "'\x1b[0m"
			);
		}
		util::appendToFile(outputFile, resultLine);
	}

	std::string logStr;

	if (info.prefixMatch) {
		logStr = "Target address : " + colorizeMatches(matchedTargetAddress, info.address) + "\n";
		logStr += "Prefix address : " + colorizeMatches(info.address, matchedTargetAddress) + "\n";
	}
	else {
		logStr = "Found Address  : " + info.address + "\n";
	}

	const unsigned int displayBitRange = _lastDisplayedKeyBitRange != 0
		? _lastDisplayedKeyBitRange
		: getDisplayBitRange(info.privateKey);

	logStr += "Private key    : " + info.privateKey.toString(16)
		+ " (Bit : " + util::format(static_cast<uint32_t>(displayBitRange)) + ")\n";

	// ========== Puzzle Address Check ==========
	std::string puzzleLine = "Puzzle address : No";
	auto it = puzzle_map.find(info.address);
	if (it == puzzle_map.end() && !matchedTargetAddress.empty()) {
		// agar prefix match hai to target address se bhi check karo
		it = puzzle_map.find(matchedTargetAddress);
	}

	if (it != puzzle_map.end()) {
		puzzleLine = "Puzzle address : yes (Number : " + std::to_string(it->second) + ")";
	}
	logStr += puzzleLine + "\n";
	// ==========================================

	logStr += "Compressed     : ";
	if (info.compressed) {
		logStr += "yes\n";
	}
	else {
		logStr += "no\n";
	}

	logStr += "Public key     : ";
	if (info.compressed) {
		logStr += info.publicKey.toString(true) + "\n";
	}
	else {
		logStr += info.publicKey.x.toString(16) + "\n";
		logStr += info.publicKey.y.toString(16) + "\n";
	}

	Logger::log(LogLevel::Info, logStr);
}

void statusCallback(KeySearchStatus info)
{
	std::string speedStr;// = std::string("SPEED: ");

	if (info.speed < 0.01) {
		speedStr = "< 0.01 MK/s";
	}
	else {
		speedStr = util::format("%.2f", info.speed) + " MK/s";
	}

	std::string totalStr = util::formatThousands(_config.totalkeys + info.total);

	std::string timeStr = util::formatSeconds((unsigned int)((_config.elapsed + info.totalTime) / 1000));

	std::string usedMemStr = util::format((info.deviceMemory - info.freeMemory) / (1024 * 1024));

	std::string totalMemStr = util::format(info.deviceMemory / (1024 * 1024));

	std::string targetStr = util::format(info.targets);

	// Fit device name in 16 characters, pad with spaces if less
	std::string devName = info.deviceName.substr(0, 16);
	devName += std::string(16 - devName.length(), ' ');

	const char* formatStr = NULL;

	if (_config.follow) {
		formatStr = "[DEV: %s %s/%sMB] [K: %s (%d bit), C: %lf %%] [I: %s (%d bit), %lu] [T: %s] [S: %s] [%s (%d bit)] [%s]\n";
	}
	else {
		formatStr = "\r[DEV: %s %s/%sMB] [K: %s (%d bit), C: %lf %%] [I: %s (%d bit), %lu] [T: %s] [S: %s] [%s (%d bit)] [%s] ";
	}

	_lastDisplayedKeyBitRange = info.nextKey.getBitRange();

	printf(formatStr, devName.c_str(), usedMemStr.c_str(), totalMemStr.c_str(), info.nextKey.toString().c_str(),
		info.nextKey.getBitRange(), getPercantage(info.nextKey), info.stride.toString().c_str(), info.stride.getBitRange(),
		info.rStrideCount, targetStr.c_str(), speedStr.c_str(), totalStr.c_str(), 
		secp256k1::uint256(_config.totalkeys + info.total).getBitRange(), timeStr.c_str());

	if (_config.checkpointFile.length() > 0) {
		uint64_t t = util::getSystemTime();
		if (t - _lastUpdate >= _config.checkpointInterval) {
			Logger::log(LogLevel::Info, "Checkpoint");
			writeCheckpoint(info.nextKey);
			_lastUpdate = t;
		}
	}
}

/**
 * Parses the start:end key pair. Possible values are:
 start
 start:end
 start:+offset
 :end
 :+offset
 */
bool parseKeyspace(const std::string& s, secp256k1::uint256& start, secp256k1::uint256& end)
{
	size_t pos = s.find(':');

	if (pos == std::string::npos) {
		start = secp256k1::uint256(s);
		end = secp256k1::N - 1;
	}
	else {
		std::string left = s.substr(0, pos);

		if (left.length() == 0) {
			start = secp256k1::uint256(1);
		}
		else {
			start = secp256k1::uint256(left);
		}

		std::string right = s.substr(pos + 1);

		if (right[0] == '+') {
			end = start + secp256k1::uint256(right.substr(1));
		}
		else {
			end = secp256k1::uint256(right);
		}
	}

	return true;
}

void usage()
{
	printf("BitCrack OPTIONS [TARGETS]\n");
	printf("Where TARGETS is one or more addresses\n\n");

	printf("--help                       Display this message\n");
	printf("-c, --compressed             Use compressed points\n");
	printf("-u, --uncompressed           Use Uncompressed points\n");
	printf("--compression  MODE          Specify compression where MODE is\n");
	printf("                                 COMPRESSED or UNCOMPRESSED or BOTH\n");
	printf("-d, --device ID              Use device ID\n");
	printf("-b, --blocks N               N blocks\n");
	printf("-t, --threads N              N threads per block\n");
	printf("-p, --points N               N points per thread\n");
	printf("-i, --in FILE                Read addresses from FILE, one per line\n");
	printf("-o, --out FILE               Write keys to FILE\n");
	printf("-f, --follow                 Follow text output\n");
	printf("-m, --mode MODE              Specify search mode where MODE is\n");
	printf("                                 ADDRESS or XPOINT\n");
	printf("--list-devices               List available devices\n");
	printf("--keyspace KEYSPACE          Specify the keyspace:\n");
	printf("                                 START:END\n");
	printf("                                 START:+COUNT\n");
	printf("                                 START\n");
	printf("                                 :END\n");
	printf("                                 :+COUNT\n");
	printf("                             Where START, END, COUNT are in hex format\n");
	printf("--stride N                   Increment by N keys at a time\n");
	printf("--rstride N                  Random stride bits[1 to 128], continue after end of range by setting up new random stride\n");
	printf("--share M/N                  Divide the keyspace into N equal shares, process the Mth share\n");
	printf("--continue FILE              Save/load progress from FILE\n");
	printf("-v, --version                Show version\n");
	printf("--prefix N                  Match the first N characters of input addresses\n");
}


/**
 Finds default parameters depending on the device
 */
typedef struct {
	int threads;
	int blocks;
	int pointsPerThread;
}DeviceParameters;

DeviceParameters getDefaultParameters(const DeviceManager::DeviceInfo& device)
{
	DeviceParameters p;
	p.threads = 256;
	p.blocks = 32;
	p.pointsPerThread = 32;

	return p;
}

static KeySearchDevice* getDeviceContext(DeviceManager::DeviceInfo& device, int blocks, int threads, int pointsPerThread)
{
	if (device.type == DeviceManager::DeviceType::CUDA) {
		return new CudaKeySearchDevice((int)device.physicalId, threads, pointsPerThread, blocks);
	}
	return NULL;
}

static void printDeviceList(const std::vector<DeviceManager::DeviceInfo>& devices)
{
	for (int i = 0; i < devices.size(); i++) {
		printf("ID:     %d\n", devices[i].id);
		printf("Name:   %s\n", devices[i].name.c_str());
		printf("Memory: %lldMB\n", devices[i].memory / ((uint64_t)1024 * 1024));
		printf("Compute units: %d\n", devices[i].computeUnits);
		printf("\n");
	}
}

bool readAddressesFromFile(const std::string& fileName, std::vector<std::string>& lines)
{
	if (fileName == "-") {
		return util::readLinesFromStream(std::cin, lines);
	}
	else {
		return util::readLinesFromStream(fileName, lines);
	}
}

int parseCompressionString(const std::string& s)
{
	std::string comp = util::toLower(s);

	if (comp == "both") {
		return PointCompressionType::BOTH;
	}

	if (comp == "compressed") {
		return PointCompressionType::COMPRESSED;
	}

	if (comp == "uncompressed") {
		return PointCompressionType::UNCOMPRESSED;
	}

	throw std::string("Invalid compression format: '" + s + "'");
}

int parseSearchModeString(const std::string& s)
{
	std::string stype = util::toLower(s);

	if (stype == "address") {
		return SearchMode::ADDRESS;
	}

	if (stype == "xpoint") {
		return  SearchMode::XPOINT;
	}

	throw std::string("Invalid search mode format: '" + s + "'");
}

static std::string getCompressionString(int mode)
{
	switch (mode) {
	case PointCompressionType::BOTH:
		return "both";
	case PointCompressionType::UNCOMPRESSED:
		return "uncompressed";
	case PointCompressionType::COMPRESSED:
		return "compressed";
	}

	throw std::string("Invalid compression setting '" + util::format(mode) + "'");
}

static std::string getSearchModeString(int mode)
{
	switch (mode) {
	case SearchMode::ADDRESS:
		return "ADDRESS";
	case SearchMode::XPOINT:
		return "XPOINT";
	}

	throw std::string("Invalid search mode setting '" + util::format(mode) + "'");
}

void writeCheckpoint(secp256k1::uint256 nextKey)
{
	std::ofstream tmp(_config.checkpointFile, std::ios::out);

	tmp << "start=" << _config.startKey.toString() << std::endl;
	tmp << "next=" << nextKey.toString() << std::endl;
	tmp << "end=" << _config.endKey.toString() << std::endl;
	tmp << "blocks=" << _config.blocks << std::endl;
	tmp << "threads=" << _config.threads << std::endl;
	tmp << "points=" << _config.pointsPerThread << std::endl;
	tmp << "compression=" << getCompressionString(_config.compression) << std::endl;
	tmp << "searchmode=" << getSearchModeString(_config.searchMode) << std::endl;
	tmp << "device=" << _config.device << std::endl;
	tmp << "elapsed=" << (_config.elapsed + util::getSystemTime() - _startTime) << std::endl;
	tmp << "stride=" << _config.stride.toString();
	tmp.close();
}

void readCheckpointFile()
{
	if (_config.checkpointFile.length() == 0) {
		return;
	}

	ConfigFileReader reader(_config.checkpointFile);

	if (!reader.exists()) {
		return;
	}

	Logger::log(LogLevel::Info, "Loading ' " + _config.checkpointFile + "'");

	std::map<std::string, ConfigFileEntry> entries = reader.read();

	_config.startKey = secp256k1::uint256(entries["start"].value);
	_config.nextKey = secp256k1::uint256(entries["next"].value);
	_config.endKey = secp256k1::uint256(entries["end"].value);

	if (_config.threads == 0 && entries.find("threads") != entries.end()) {
		_config.threads = util::parseUInt32(entries["threads"].value);
	}
	if (_config.blocks == 0 && entries.find("blocks") != entries.end()) {
		_config.blocks = util::parseUInt32(entries["blocks"].value);
	}
	if (_config.pointsPerThread == 0 && entries.find("points") != entries.end()) {
		_config.pointsPerThread = util::parseUInt32(entries["points"].value);
	}
	if (entries.find("compression") != entries.end()) {
		_config.compression = parseCompressionString(entries["compression"].value);
	}
	if (entries.find("searchmode") != entries.end()) {
		_config.searchMode = parseSearchModeString(entries["searchmode"].value);
	}
	if (entries.find("elapsed") != entries.end()) {
		_config.elapsed = util::parseUInt32(entries["elapsed"].value);
	}
	if (entries.find("stride") != entries.end()) {
		_config.stride = util::parseUInt64(entries["stride"].value);
	}

	_config.totalkeys = (_config.nextKey - _config.startKey).toUint64();
}

int run()
{
	if (_config.device < 0 || _config.device >= _devices.size()) {
		Logger::log(LogLevel::Error, "device " + util::format(_config.device) + " does not exist");
		return 1;
	}

	_config.range = _config.endKey;
	_config.range = _config.range.sub(_config.nextKey);
	std::cout << "\n==================================================================================================\n";
	std::cout << BG_MAGENTA << R"(|     BitCrack_Prefix v1.02 Forked by Zahid888 [TipBTC :: 1BGvwggxfCaHGykKrVXX7fk8GYaLQpeixA]    |)" << RESET << "\n";
	std::cout << "==================================================================================================\n";
	Logger::log(LogLevel::Info, "Compression : " + getCompressionString(_config.compression));
	Logger::log(LogLevel::Info, "Seach mode  : " + getSearchModeString(_config.searchMode));
	Logger::log(LogLevel::Info, "Starting at : " + _config.nextKey.toString() + " (" + std::to_string(_config.nextKey.getBitRange()) + " bit)");
	Logger::log(LogLevel::Info, "Ending at   : " + _config.endKey.toString() + " (" + std::to_string(_config.endKey.getBitRange()) + " bit)");
	Logger::log(LogLevel::Info, "Range       : " + _config.range.toString() + " (" + std::to_string(_config.range.getBitRange()) + " bit)");
	if (_config.randomStride)
		Logger::log(LogLevel::Info, "RStride     : " + util::format(_config.randomSrtrideBits) + " bit");
	else
		Logger::log(LogLevel::Info, "Stride      : " + _config.stride.toString());

	//Logger::log(LogLevel::Info, "Counting by : " + _config.stride.toString() + " (" + std::to_string(_config.stride.getBitRange()) + " bit)");

	try {

		_lastUpdate = util::getSystemTime();
		_startTime = util::getSystemTime();

		// Use default parameters if they have not been set
		DeviceParameters params = getDefaultParameters(_devices[_config.device]);

		if (_config.blocks == 0) {
			_config.blocks = params.blocks;
		}

		if (_config.threads == 0) {
			_config.threads = params.threads;
		}

		if (_config.pointsPerThread == 0) {
			_config.pointsPerThread = params.pointsPerThread;
		}

		// Get device context
		KeySearchDevice* device = getDeviceContext(_devices[_config.device], _config.blocks, _config.threads, _config.pointsPerThread);

		KeyFinder finder(_config.nextKey, _config.endKey, _config.compression, _config.searchMode, device, _config.stride,
			_config.randomStride, _config.continueAfterEnd, _config.randomSrtrideBits);

		finder.setResultCallback(resultCallback);
		finder.setStatusInterval(_config.statusInterval);
		finder.setStatusCallback(statusCallback);

		finder.init();

		if (!_config.prefixRanges.empty()) {
			finder.setPrefixRanges(_config.prefixRanges);
		}

		if (!_config.targetsFile.empty()) {
			finder.setTargets(_config.targetsFile);
		}
		else {
			finder.setTargets(_config.targets);
		}

		finder.run();

		delete device;
	}
	catch (KeySearchException ex) {
		Logger::log(LogLevel::Info, "Error: " + ex.msg);
		return 1;
	}

	return 0;
}

/**
 * Parses a string in the form of x/y
 */
bool parseShare(const std::string& s, uint32_t& idx, uint32_t& total)
{
	size_t pos = s.find('/');
	if (pos == std::string::npos) {
		return false;
	}

	try {
		idx = util::parseUInt32(s.substr(0, pos));
	}
	catch (...) {
		return false;
	}

	try {
		total = util::parseUInt32(s.substr(pos + 1));
	}
	catch (...) {
		return false;
	}

	if (idx == 0 || total == 0) {
		return false;
	}

	if (idx > total) {
		return false;
	}

	return true;
}

int main(int argc, char** argv)
{
	bool optCompressed = false;
	bool optUncompressed = false;
	bool listDevices = false;
	bool optShares = false;
	bool optThreads = false;
	bool optBlocks = false;
	bool optPoints = false;

	uint32_t shareIdx = 0;
	uint32_t numShares = 0;

	// Catch --help first
	for (int i = 1; i < argc; i++) {
		if (std::string(argv[i]) == "--help") {
			usage();
			return 0;
		}
	}

	// Check for supported devices
	try {
		_devices = DeviceManager::getDevices();

		if (_devices.size() == 0) {
			Logger::log(LogLevel::Error, "No devices available");
			return 1;
		}
	}
	catch (DeviceManager::DeviceManagerException ex) {
		Logger::log(LogLevel::Error, "Error detecting devices: " + ex.msg);
		return 1;
	}

	// Check for arguments
	if (argc == 1) {
		usage();
		return 0;
	}


	CmdParse parser;
	parser.add("-d", "--device", true);
	parser.add("-t", "--threads", true);
	parser.add("-b", "--blocks", true);
	parser.add("-p", "--points", true);
	parser.add("-d", "--device", true);
	parser.add("-c", "--compressed", false);
	parser.add("-u", "--uncompressed", false);
	parser.add("", "--compression", true);
	parser.add("-i", "--in", true);
	parser.add("-o", "--out", true);
	parser.add("-f", "--follow", false);
	parser.add("-m", "--mode", true);
	parser.add("", "--list-devices", false);
	parser.add("", "--keyspace", true);
	parser.add("", "--continue", true);
	parser.add("", "--share", true);
	parser.add("", "--stride", true);
	parser.add("", "--rstride", true);
	parser.add("", "--prefix", true);
	parser.add("-v", "--version", false);


	try {
		parser.parse(argc, argv);
	}
	catch (std::string err) {
		Logger::log(LogLevel::Error, "Error: " + err);
		return 1;
	}

	std::vector<OptArg> args = parser.getArgs();

	for (unsigned int i = 0; i < args.size(); i++) {
		OptArg optArg = args[i];
		std::string opt = args[i].option;

		try {
			if (optArg.equals("-t", "--threads")) {
				_config.threads = util::parseUInt32(optArg.arg);
				optThreads = true;
			}
			else if (optArg.equals("-b", "--blocks")) {
				_config.blocks = util::parseUInt32(optArg.arg);
				optBlocks = true;
			}
			else if (optArg.equals("-p", "--points")) {
				_config.pointsPerThread = util::parseUInt32(optArg.arg);
				optPoints = true;
			}
			else if (optArg.equals("-d", "--device")) {
				_config.device = util::parseUInt32(optArg.arg);
			}
			else if (optArg.equals("-c", "--compressed")) {
				optCompressed = true;
			}
			else if (optArg.equals("-u", "--uncompressed")) {
				optUncompressed = true;
			}
			else if (optArg.equals("-v", "--version")) {
				printf("BitCrack v" RELEASE "\n");
				return 0;
			}
			else if (optArg.equals("", "--compression")) {
				_config.compression = parseCompressionString(optArg.arg);
			}
			else if (optArg.equals("-m", "--mode")) {
				_config.searchMode = parseSearchModeString(optArg.arg);
			}
			else if (optArg.equals("-i", "--in")) {
				_config.targetsFile = optArg.arg;
			}
			else if (optArg.equals("", "--prefix")) {
				_config.prefixLength = util::parseUInt32(optArg.arg);

				if (_config.prefixLength == 0) {
					throw std::string("prefix length must be greater than zero");
				}
			}
			else if (optArg.equals("-o", "--out")) {
				_config.resultsFile = optArg.arg;
			}
			else if (optArg.equals("", "--list-devices")) {
				listDevices = true;
			}
			else if (optArg.equals("", "--continue")) {
				_config.checkpointFile = optArg.arg;
			}
			else if (optArg.equals("", "--keyspace")) {
				secp256k1::uint256 start;
				secp256k1::uint256 end;

				parseKeyspace(optArg.arg, start, end);

				if (start.cmp(secp256k1::N) > 0) {
					throw std::string("argument is out of range");
				}
				if (start.isZero()) {
					throw std::string("argument is out of range");
				}

				if (end.cmp(secp256k1::N) > 0) {
					throw std::string("argument is out of range");
				}

				if (start.cmp(end) > 0) {
					throw std::string("Invalid argument");
				}

				_config.startKey = start;
				_config.nextKey = start;
				_config.endKey = end;
			}
			else if (optArg.equals("", "--share")) {
				if (!parseShare(optArg.arg, shareIdx, numShares)) {
					throw std::string("Invalid argument");
				}
				optShares = true;
			}
			else if (optArg.equals("", "--stride")) {
				try {
					_config.stride = secp256k1::uint256(optArg.arg);
				}
				catch (...) {
					throw std::string("invalid argument: : expected hex string");
				}

				if (_config.stride.cmp(secp256k1::N) >= 0) {
					throw std::string("argument is out of range");
				}

				if (_config.stride.cmp(0) == 0) {
					throw std::string("argument is out of range");
				}
			}
			else if (optArg.equals("-f", "--follow")) {
				_config.follow = true;
			}
			else if (optArg.equals("", "--rstride")) {
				_config.randomSrtrideBits = util::parseUInt32(optArg.arg);
				if (_config.randomSrtrideBits > 1) {
					_config.randomStride = true;
					_config.continueAfterEnd = true;
				}
			}
		}
		catch (std::string err) {
			Logger::log(LogLevel::Error, "Error " + opt + ": " + err);
			return 1;
		}
	}

	if (_config.continueAfterEnd && !_config.randomStride) {
		Logger::log(LogLevel::Error, "Can't use --conte without --rs, check -h for more details.");
		return 1;
	}


	if (listDevices) {
		printDeviceList(_devices);
		return 0;
	}

	// Verify device exists
	if (_config.device < 0 || _config.device >= _devices.size()) {
		Logger::log(LogLevel::Error, "device " + util::format(_config.device) + " does not exist");
		return 1;
	}

	// Parse operands
	std::vector<std::string> ops = parser.getOperands();

	// If there are no operands, then we must be reading from a file, otherwise
	if (_config.searchMode == SearchMode::ADDRESS) {
		// expect addresses on the commandline
		if (ops.size() == 0) {
			if (_config.targetsFile.length() == 0) {
				Logger::log(LogLevel::Error, "Missing arguments");
				usage();
				return 1;
			}
		}
		else {
			for (unsigned int i = 0; i < ops.size(); i++) {
				if (!Address::verifyAddress(ops[i])) {
					Logger::log(LogLevel::Error, "Invalid address '" + ops[i] + "'");
					return 1;
				}
				_config.targets.push_back(ops[i]);
			}
		}
	}
	else {
		// expect xpoints on the commandline
		if (ops.size() == 0) {
			if (_config.targetsFile.length() == 0) {
				Logger::log(LogLevel::Error, "Missing arguments");
				usage();
				return 1;
			}
		}
		else {
			for (unsigned int i = 0; i < ops.size(); i++) {
				if (!XPoint::verifyXPoint(ops[i])) {
					Logger::log(LogLevel::Error, "Invalid xpoint '" + ops[i] + "'");
					return 1;
				}
				_config.targets.push_back(ops[i]);
			}
		}
	}

	// Calculate where to start and end in the keyspace when the --share option is used
	if (optShares) {
		Logger::log(LogLevel::Info, "Share " + util::format(shareIdx) + " of " + util::format(numShares));
		secp256k1::uint256 numKeys = _config.endKey - _config.nextKey + 1;

		secp256k1::uint256 diff = numKeys.mod(numShares);
		numKeys = numKeys - diff;

		secp256k1::uint256 shareSize = numKeys.div(numShares);

		secp256k1::uint256 startPos = _config.nextKey + (shareSize * (shareIdx - 1));

		if (shareIdx < numShares) {
			secp256k1::uint256 endPos = _config.nextKey + (shareSize * (shareIdx)) - 1;
			_config.endKey = endPos;
		}

		_config.nextKey = startPos;
		_config.startKey = startPos;
	}

	// Check option for compressed, uncompressed, or both
	if (optCompressed && optUncompressed) {
		_config.compression = PointCompressionType::BOTH;
	}
	else if (optCompressed) {
		_config.compression = PointCompressionType::COMPRESSED;
	}
	else if (optUncompressed) {
		_config.compression = PointCompressionType::UNCOMPRESSED;
	}

	if (_config.checkpointFile.length() > 0) {
		readCheckpointFile();
	}

	if (_config.searchMode == SearchMode::XPOINT && _config.compression != PointCompressionType::COMPRESSED) {
		Logger::log(LogLevel::Error, "'XPOINT' search mode not valid with compression '" + getCompressionString(_config.compression) + "'");
		return 1;
	}

	if (_config.prefixLength > 0) {
		if (_config.searchMode != SearchMode::ADDRESS) {
			Logger::log(
				LogLevel::Error,
				"--prefix can only be used with ADDRESS search mode"
			);
			return 1;
		}

		std::vector<std::string> prefixSources;

		if (!_config.targetsFile.empty()) {
			std::ifstream prefixFile(_config.targetsFile.c_str());

			if (!prefixFile.is_open()) {
				Logger::log(
					LogLevel::Error,
					"Unable to open '" + _config.targetsFile + "'"
				);
				return 1;
			}

			std::string line;

			while (std::getline(prefixFile, line)) {
				util::removeNewline(line);
				line = util::trim(line);

				if (!line.empty()) {
					prefixSources.push_back(line);
				}
			}
		}
		else {
			prefixSources = _config.targets;
		}

		_config.prefixTargetAddresses = prefixSources;

		for (const std::string& address : prefixSources) {
			if (_config.prefixLength > address.length()) {
				Logger::log(
					LogLevel::Error,
					"Prefix length is greater than address length"
				);
				return 1;
			}

			std::string prefix = address.substr(0, _config.prefixLength);

			secp256k1::uint256 minimum;
			secp256k1::uint256 maximum;

			Base58::getMinMaxFromPrefix(prefix, minimum, maximum);

			base58PrefixRange range;

			minimum.exportWords(
				range.min,
				8,
				secp256k1::uint256::BigEndian
			);

			maximum.exportWords(
				range.max,
				8,
				secp256k1::uint256::BigEndian
			);

			_config.prefixTargets.push_back(prefix);
			_config.prefixRanges.push_back(range);
		}
	}

	return run();
}