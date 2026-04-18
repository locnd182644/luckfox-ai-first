# CLAUDE.md — Luckfox AI First

## What is this project?
Luckfox AI First is Embedded Linux Project, using AI to generate code for Luckfox Device.

## Repository layout

```text
app/Peripherals/GPIO        Application for General-Purpose Input/Output
app/Peripherals/ADC         Application for ADC
app/Peripherals/UART        Application for UART
...
app/RKNN                    Application RKNPU Programming, run AI on Device
docs/                       Markdown documentation
config/                     About Configuration
kernel/                     About Kernel
conversations/              Log conversation with Claude Code
```

## Target board
- Board: **Luckfox Pico Plus**
- IP: `192.168.137.2`
- SSH/SCP: `ssh root@192.168.1.119` / `scp <file> root@192.168.1.119:/workspace/`

## Coding convention
- Reference: https://www.kernel.org/doc/html/latest/process/coding-style.html

## Conversation logs
- All conversations with Claude Code are saved in `conversations/`
- Log file name format: `YYYY-MM-DD_<summary>.md`