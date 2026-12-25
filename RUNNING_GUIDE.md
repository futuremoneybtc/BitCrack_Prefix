# BitCrack Prefix – Running Guide

## 1. System Requirements

- Windows 10/11 (64-bit).
- NVIDIA GPU with CUDA support.
- Latest compatible NVIDIA Graphics Driver.
- Microsoft Visual C++ Redistributable 2015–2022 (x64).

**Download Visual C++ Redistributable:**

https://aka.ms/vc14/vc_redist.x64.exe

*Note: A separate CUDA Toolkit installation is not required.*

## 2. Input File Requirements

- Maximum **500 Bitcoin addresses** per input file.
- Use fewer addresses whenever possible for better scanning performance.
- Keep the input file in the application folder or provide its full path.

**Important:** The number of input addresses can affect scanning performance. For optimal speed, use only the addresses you actually need to search.

## 3. GPU Performance Settings

Set `-b`, `-t`, and `-p` according to your GPU capabilities.

Recommended starting configurations:

| GPU | -b | -t | -p |
|---|---:|---:|---:|
| NVIDIA GTX 1050 Ti | 64 | 128 | 256 |
| NVIDIA RTX 3060 Ti | 128 | 256 | 512 |

These are recommended starting values. Actual performance may vary depending on GPU, driver and system configuration.

## 4. Enable Colors in Windows CMD

If colored output is not displayed correctly, execute:

```cmd
reg add HKCU\Console /v VirtualTerminalLevel /t REG_DWORD /d 1 /f
```

Close and reopen Command Prompt after executing the command.

## 5. Unicode Display Issues

If Unicode characters are not displayed correctly, execute:

```cmd
chcp 65001
```

Use a terminal font that supports the required Unicode characters.

## 6. Running the Application

1. Download `BitCrack.exe` from GitHub Releases.
2. Place the executable and required input file in a folder.
3. Open Command Prompt (CMD) in that folder.
4. Configure `-b`, `-t`, and `-p` according to your GPU.
5. Run the application with your desired search parameters.

To view available commands and options:

```cmd
BitCrack.exe --help
```

To check available GPU devices:

```cmd
BitCrack.exe --list-devices
```

## 7. Troubleshooting

- **Missing DLL error:** Install Microsoft Visual C++ Redistributable (x64).
- **GPU not detected:** Update your NVIDIA Graphics Driver.
- **Incorrect colors:** Enable Virtual Terminal processing using the command above.
- **Unicode display issues:** Switch to UTF-8 code page and use a compatible terminal font.

**Important:** Run the application through Command Prompt (CMD) for proper output and logging.

Use this software only for authorized testing and recovery of wallets you own or have permission to access.
