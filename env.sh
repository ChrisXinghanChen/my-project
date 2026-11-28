# Source this file to work in the n6-edge-ai workspace:  source fall-detect/env.sh
# It overrides the global ZEPHYR_BASE / venv set in ~/.bashrc for other workspaces.
_ws="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
[ -n "$VIRTUAL_ENV" ] && command -v deactivate >/dev/null && deactivate
source "$_ws/.venv/bin/activate"
export ZEPHYR_BASE="$_ws/zephyr"
export ZEPHYR_TOOLCHAIN_VARIANT=zephyr
export ZEPHYR_SDK_INSTALL_DIR="$HOME/Development/zephyr-sdk-1.0.1"
export PATH="/opt/STMicroelectronics/STM32Cube/STM32CubeProgrammer/bin:$PATH"
echo "n6-edge-ai workspace: $_ws (ZEPHYR_BASE=$ZEPHYR_BASE)"
unset _ws
