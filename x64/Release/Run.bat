
@echo off
setlocal EnableDelayedExpansion
BitCrack.exe -b 128 -t 256 -p 512 -i 256PuzzleAddresses.txt --prefix 8 --keyspace 400000000000000000:3ffffffffffffffffff --rstride 45
timeout /t 0 >nul
goto loop
