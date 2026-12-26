# BitCrack_Prefix

It is a modified version of [BitCrack](https://github.com/brichard19/BitCrack) by [brichard19](https://github.com/brichard19),
based on [bitcrack2-by-Kanha-Vishva](https://github.com/Mari01d/bitcrack2-by-Kanha-Vishva),
with Base58 prefix-range search support.

Thank you him for his hardwork.

## Note: It's a experimental project.
# Changes 

- Changes is below, Everything else is same as original BitCrack and bitcrack2-by-Kanha-Vishva.

## Base58 Prefix Search

`BitCrack_Prefix` supports GPU-accelerated Base58 prefix-range searching through the `--prefix` option.
This feature searches for generated Bitcoin addresses that begin with the same characters as one or more
target addresses.

```text
--prefix N
```

`N` specifies the number of Base58 characters to compare from the beginning of each target address. For example,
`--prefix 5` uses the first five characters of every target address. The program converts each prefix into its
corresponding numeric range and sends the ranges to the GPU for efficient matching.

### Discussion Thread
- Bitcointalk - https://bitcointalk.org/index.php?topic=5604166.0
- Youtube     - https://www.youtube.com/@CuriosityLabs888

### Prefix Search Example with Stride
<img width="1555" height="692" alt="Animation" src="https://github.com/user-attachments/assets/32c02477-9f6e-49b9-a6b5-69d80efb2f5b" />

```sh
BitCrack.exe -b 64 -t 128 -p 256 --prefix 6 --keyspace ef65c7ee5671:fffffffffffffffffff --stride ef65c7ee5671 1PWo3JeB9jrGwfHDNpdGK54CRas7fsVzXU
[2026-12-15.15:04:47] [Info] Compression : compressed
[2026-12-15.15:04:47] [Info] Seach mode  : ADDRESS
[2026-12-15.15:04:47] [Info] Starting at : EF65C7EE5671 (48 bit)
[2026-12-15.15:04:47] [Info] Ending at   : FFFFFFFFFFFFFFFFFFF (76 bit)
[2026-12-15.15:04:47] [Info] Range       : FFFFFFF109A3811A98E (76 bit)
[2026-12-15.15:04:47] [Info] Stride      : EF65C7EE5671
[2026-12-15.15:04:47] [Info] Initializing NVIDIA GeForce GTX 1050 Ti
[2026-12-15.15:04:47] [Info] Generating 2,097,152 starting points (80.0MB)
[2026-12-15.15:04:48] [Info] 10.0%  20.0%  30.0%  40.0%  50.0%  60.0%  70.0%  80.0%  90.0%  100.0%
[2026-12-15.15:04:49] [Info] Done

[2026-12-15.15:04:50] [Info] !! Keep Trying !! Prefix Found !! Written to 'Prefix_Found.txt'
[2026-12-15.15:04:50] [Info] Target address : 1PWo3JeB9jrGwfHDNpdGK54CRas7fsVzXU
                             Prefix address : 1PWo3JeB9jvJCyLDWJY8PkMvFAHXXPm4kc
                             Private key : 68B1AC36A8BE7C7824 (Bit : 71)
                             Compressed  : yes
                             Public key  : 0255C49585E3201F766FE710B233AA9C1AA1F4262766EA3E5ECCA87CF669FE09D6

[DEV: NVIDIA GeForce G 1060/4095MB] [K: 7B707B25DAEEC2E5671 (75 bit), C: 48.218507 %] [I: EF65C7EE5671 (48 bit), 1] [T: 1] [S: 37.84 MK/s] [138,412,032 (28 bit)] [00:00:01]
[2026-12-15.15:04:53] [Info] !! Keep Trying !! Prefix Found !! Written to 'Prefix_Found.txt'
[2026-12-15.15:04:53] [Info] Target address : 1PWo3JeB9jrGwfHDNpdGK54CRas7fsVzXU
                             Prefix address : 1PWo3JuiMT7wm2285TfKfKKBmXWd1Dkyse
                             Private key : 83BB37DA49551FE0147 (Bit : 75)
                             Compressed  : yes
                             Public key  : 0277966848361614F1BD7943703052A05D7107DA65F1148FAD43E994BAD00CDF6F

[DEV: NVIDIA GeForce G 1060/4095MB] [K: B928B8B14D37E4E5671 (76 bit), C: 72.327761 %] [I: EF65C7EE5671 (48 bit), 1] [T: 1] [S: 37.55 MK/s] [207,618,048 (28 bit)] [00:00:03]
[2026-12-15.15:04:57] [Info] !! Keep Trying !! Prefix Found !! Written to 'Prefix_Found.txt'
[2026-12-15.15:04:57] [Info] Target address : 1PWo3JeB9jrGwfHDNpdGK54CRas7fsVzXU
                             Prefix address : 1PWo3JMe1VXL2yTKtBxpkuxntfRV2RuQv8
                             Private key : EE0DC5E227465C363A8 (Bit : 76)
                             Compressed  : yes
                             Public key  : 03AF6FC7753C9F1E5FB5B3E80DFA62886DA33A552964E778B4A8EF649DC307F971

[DEV: NVIDIA GeForce G 1060/4095MB] [K: F6E0F63CBF8106E5671 (76 bit), C: 96.437015 %] [I: EF65C7EE5671 (48 bit), 1] [T: 1] [S: 37.53 MK/s] [276,824,064 (29 bit)] [00:00:05]
[2026-12-15.15:04:57] [Info] Reached end of keyspace
```

Multiple target addresses can be supplied:

```sh
BitCrack.exe -b 64 -t 128 -p 256 --prefix 6 --keyspace ef65c7ee5671:fffffffffffffffffff --stride ef65c7ee5671 1PWo3JeB9jrGwfHDNpdGK54CRas7fsVzXU 1PWo3JuiMT7wm2285TfKfKKBmXWd1Dkyse
[2026-12-15.15:05:50] [Info] Compression : compressed
[2026-12-15.15:05:50] [Info] Seach mode  : ADDRESS
[2026-12-15.15:05:50] [Info] Starting at : EF65C7EE5671 (48 bit)
[2026-12-15.15:05:50] [Info] Ending at   : FFFFFFFFFFFFFFFFFFF (76 bit)
[2026-12-15.15:05:50] [Info] Range       : FFFFFFF109A3811A98E (76 bit)
[2026-12-15.15:05:50] [Info] Stride      : EF65C7EE5671
[2026-12-15.15:05:50] [Info] Initializing NVIDIA GeForce GTX 1050 Ti
[2026-12-15.15:05:50] [Info] Generating 2,097,152 starting points (80.0MB)
[2026-12-15.15:05:51] [Info] 10.0%  20.0%  30.0%  40.0%  50.0%  60.0%  70.0%  80.0%  90.0%  100.0%
[2026-12-15.15:05:52] [Info] Done

[2026-12-15.15:05:52] [Info] !! Keep Trying !! Prefix Found !! Written to 'Prefix_Found.txt'
[2026-12-15.15:05:52] [Info] Target address : 1PWo3JeB9jrGwfHDNpdGK54CRas7fsVzXU
                             Prefix address : 1PWo3JeB9jvJCyLDWJY8PkMvFAHXXPm4kc
                             Private key : 68B1AC36A8BE7C7824 (Bit : 71)
                             Compressed  : yes
                             Public key  : 0255C49585E3201F766FE710B233AA9C1AA1F4262766EA3E5ECCA87CF669FE09D6

[DEV: NVIDIA GeForce G 1060/4095MB] [K: 7B707B25DAEEC2E5671 (75 bit), C: 48.218507 %] [I: EF65C7EE5671 (48 bit), 1] [T: 2] [S: 37.53 MK/s] [138,412,032 (28 bit)] [00:00:01]
[2026-12-15.15:05:56] [Info] !! Congratulations !! Target Found !! Written to 'Target_Found.txt'
[2026-12-15.15:05:56] [Info] Address     : 1PWo3JuiMT7wm2285TfKfKKBmXWd1Dkyse
                             Private key : 83BB37DA49551FE0147 (Bit : 75)
                             Compressed  : yes
                             Public key  : 0277966848361614F1BD7943703052A05D7107DA65F1148FAD43E994BAD00CDF6F

[DEV: NVIDIA GeForce G 1060/4095MB] [K: B928B8B14D37E4E5671 (76 bit), C: 72.327761 %] [I: EF65C7EE5671 (48 bit), 1] [T: 1] [S: 37.53 MK/s] [207,618,048 (28 bit)] [00:00:03]
[2026-12-15.15:05:59] [Info] !! Keep Trying !! Prefix Found !! Written to 'Prefix_Found.txt'
[2026-12-15.15:05:59] [Info] Target address : 1PWo3JeB9jrGwfHDNpdGK54CRas7fsVzXU
                             Prefix address : 1PWo3JMe1VXL2yTKtBxpkuxntfRV2RuQv8
                             Private key : EE0DC5E227465C363A8 (Bit : 76)
                             Compressed  : yes
                             Public key  : 03AF6FC7753C9F1E5FB5B3E80DFA62886DA33A552964E778B4A8EF649DC307F971

[DEV: NVIDIA GeForce G 1060/4095MB] [K: F6E0F63CBF8106E5671 (76 bit), C: 96.437015 %] [I: EF65C7EE5671 (48 bit), 1] [T: 1] [S: 37.53 MK/s] [276,824,064 (29 bit)] [00:00:05]
[2026-12-15.15:06:00] [Info] Reached end of keyspace
```

Multiple targets can also be loaded from a file containing one address per line:

```sh
BitCrack.exe -b 64 -t 128 -p 256 -i 256PuzzleAddresses.txt --prefix 7 --keyspace 2433cdc079d23:fffffffffffffffffff --stride 2433cdc079d23
[2026-12-15.14:46:03] [Info] Compression : compressed
[2026-12-15.14:46:03] [Info] Seach mode  : ADDRESS
[2026-12-15.14:46:03] [Info] Starting at : 2433CDC079D23 (50 bit)
[2026-12-15.14:46:03] [Info] Ending at   : FFFFFFFFFFFFFFFFFFF (76 bit)
[2026-12-15.14:46:03] [Info] Range       : FFFFFFDBCC323F862DC (76 bit)
[2026-12-15.14:46:03] [Info] Stride      : 2433CDC079D23
[2026-12-15.14:46:03] [Info] Initializing NVIDIA GeForce GTX 1050 Ti
[2026-12-15.14:46:03] [Info] Generating 2,097,152 starting points (80.0MB)
[2026-12-15.14:46:04] [Info] 10.0%  20.0%  30.0%  40.0%  50.0%  60.0%  70.0%  80.0%  90.0%  100.0%
[2026-12-15.14:46:06] [Info] Done
[2026-12-15.14:46:06] [Info] Loading addresses from '256PuzzleAddresses.txt'
[2026-12-15.14:46:06] [Info] 259 addresses loaded (0.0MB)
[2026-12-15.14:46:06] [Info] Allocating bloom filter (0.0MB)
[2026-12-15.14:46:06] [Info] Allocating bloom filter (0.0MB)

[2026-12-15.14:46:06] [Info] !! Congratulations !! Target Found !! Written to 'Target_Found.txt'
[2026-12-15.14:46:06] [Info] Address     : 1MVDYgVaSN6iKKEsbzRUAYFrYJadLYZvvZ
                             Private key : BEBB3940CD0FC1491 (Bit : 68)
                             Compressed  : yes
                             Public key  : 031FE02F1D740637A7127CDFE8A77A8A0CFC6435F85E7EC3282CB6243C0A93BA1B

[DEV: NVIDIA GeForce G 1060/4095MB] [K: 7EB55045DE2D6879D23 (75 bit), C: 49.495412 %] [I: 2433CDC079D23 (50 bit), 1] [T: 258] [S: 31.84 MK/s] [58,720,256 (26 bit)] [00:00:00]
[2026-12-15.14:46:08] [Info] !! Keep Trying !! Prefix Found !! Written to 'Prefix_Found.txt'
[2026-12-15.14:46:08] [Info] Target address : 1Bxk4CQdqL9p22JEtDfdXMsng1XacifUtE
                             Prefix address : 1Bxk4CQ8c96qGgbEEBKR3vr1FSd7EDE2LW
                             Private key : 845E442E6830A377B99 (Bit : 75)
                             Compressed  : yes
                             Public key  : 0277C790EAAC3AD62DC2C1A2DB599D51CD5CBAF63C14281DEFDC347369703DF61E

[DEV: NVIDIA GeForce G 1060/4095MB] [K: FD6AA067888D1079D23 (76 bit), C: 98.990824 %] [I: 2433CDC079D23 (50 bit), 1] [T: 258] [S: 31.84 MK/s] [117,440,512 (27 bit)] [00:00:01]
[2026-12-15.14:46:10] [Info] Reached end of keyspace
```

Prefix search behavior:

- Prefix length is measured in Base58 characters.
- The prefix is taken from the beginning of each target address.
- Multiple target addresses and prefix ranges are supported.
- Prefix matches are written to `Prefix_Found.txt` by default.
- The full target address and the generated matching address are displayed in the console.
- Matching characters are highlighted in the console output.
- `--prefix` is available only in `ADDRESS` search mode.
- `--prefix` cannot be used with `XPOINT` mode.
- The prefix length must be greater than zero and cannot exceed the target address length.
- Prefix search reports matching prefixes; it does not require the complete target address to be found.

## Attribution

This project is based on:

- Original code by @kanhavishva, which can be found in https://codesandbox.io/p/sandbox/kanhavishvabitcrack2-l758l
- [`Mari01d/bitcrack2-by-Kanha-Vishva`](https://github.com/Mari01d/bitcrack2-by-Kanha-Vishva)
- [`brichard19/BitCrack`](https://github.com/brichard19/BitCrack)

Use this software only for testing, research, and recovery of keys or wallets that you own or are explicitly
authorized to access.

# Building
### Windows
- Microsoft Visual Studio Community 2022
- CUDA version 12.8

# License
BitCrack is licensed under MIT License.

## Donation
- BTC: 1BGvwggxfCaHGykKrVXX7fk8GYaLQpeixA

## __Disclaimer__
ALL THE CODES, PROGRAM AND INFORMATION ARE FOR EDUCATIONAL PURPOSES ONLY. USE IT AT YOUR OWN RISK. THE DEVELOPER WILL NOT BE RESPONSIBLE FOR ANY LOSS, DAMAGE OR CLAIM ARISING FROM USING THIS PROGRAM.
