# fall-detect

Edge-AI IMU application (fall detection) on the NUCLEO-N657X0-Q (STM32N657, Cortex-M55 + Neural-ART NPU), Zephyr RTOS.

## Workspace layout

```
n6-edge-ai/              west workspace (topdir)
├── .venv/               Python venv (west + Zephyr requirements)
├── fall-detect/         this repo (west manifest repo)
├── zephyr/              Zephyr v4.5.0
├── modules/             hal_stm32, cmsis, cmsis_6, cmsis-nn
└── optional/modules/lib/tflite-micro
```

## Host prerequisites

- Zephyr SDK 1.0.1 at `~/Development/zephyr-sdk-1.0.1`
- STM32CubeProgrammer >= 2.18 (provides `STM32_Programmer_CLI` and `STM32_SigningTool_CLI`)
- WSL2: `usbipd-win` on Windows to pass the ST-LINK through to WSL

## Setup from scratch

```bash
mkdir n6-edge-ai && cd n6-edge-ai
git clone git@github.com:ChrisXinghanChen/fall-detect.git
python3 -m venv .venv && . .venv/bin/activate && pip install west
unset ZEPHYR_BASE            # ~/.bashrc points it at another workspace
west init -l fall-detect
west update --narrow -o=--depth=1
pip install -r zephyr/scripts/requirements-base.txt \
            -r zephyr/scripts/requirements-build-test.txt \
            -r zephyr/scripts/requirements-run-test.txt
```

## Every new shell

```bash
cd ~/Development/n6-edge-ai && source fall-detect/env.sh
```

## Build and flash the app

```bash
west build -p -b nucleo_n657x0_q fall-detect/app -d build/fall-detect
west flash -d build/fall-detect
```

Console (ST-LINK virtual COM port, 115200 8N1): `/dev/ttyACM0` once the ST-LINK is attached to WSL.

## Build and flash (blinky smoke test)

```bash
west build -p -b nucleo_n657x0_q zephyr/samples/basic/blinky -d build/blinky
west flash -d build/blinky
```

Boot jumpers (set before powering the board):

| Mode                         | JP1 (BOOT0) | JP2 (BOOT1) |
|------------------------------|-------------|-------------|
| Flash / debug                | pos 1 (0)   | pos 2 (1)   |
| Run from external flash      | pos 1 (0)   | pos 1 (0)   |

Flash with BOOT1=1, then move JP2 to position 1 and power-cycle to run.

WSL2: attach the ST-LINK from Windows (admin PowerShell once for `bind`):

```powershell
usbipd list
usbipd bind --busid <BUSID>
usbipd attach --wsl --busid <BUSID>
```
