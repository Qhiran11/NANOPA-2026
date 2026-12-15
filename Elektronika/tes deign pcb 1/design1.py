import os
import sys

# =====================================================
# SET PATH LIBRARY KICAD (SEBELUM IMPORT SKIDL)
# =====================================================
KICAD_SYMBOL_PATH = r"D:\KICAD\share\kicad\symbols"

if not os.path.exists(KICAD_SYMBOL_PATH):
    print("❌ ERROR: Folder KiCad symbols tidak ditemukan")
    sys.exit(1)

os.environ["KICAD_SYMBOL_DIR"]  = KICAD_SYMBOL_PATH
os.environ["KICAD6_SYMBOL_DIR"] = KICAD_SYMBOL_PATH
os.environ["KICAD7_SYMBOL_DIR"] = KICAD_SYMBOL_PATH
os.environ["KICAD8_SYMBOL_DIR"] = KICAD_SYMBOL_PATH

# =====================================================
# IMPORT SKIDL
# =====================================================
from skidl import *
set_default_tool(KICAD)

print(f"✅ KiCad symbols path OK: {KICAD_SYMBOL_PATH}")

# =====================================================
# NET GLOBAL
# =====================================================
VCC = Net("VCC")
GND = Net("GND")
VCC.drive = POWER
GND.drive = POWER

# =====================================================
# STM32 HEADER (MALE, GENERIC)
# =====================================================
stm32 = Part(
    "Connector_Generic",
    "Conn_02x20",
    value="STM32F4_HEADER",
    footprint="Connector_PinHeader_2.54mm:PinHeader_2x20_P2.54mm_Vertical"
)

# =====================================================
# MOTOR HEADER (4x FEMALE 6 PIN)
# =====================================================
motor_gpio = [
    ["PB13", "PB14", "PB11", "PB12"],
    ["PE13", "PE14", "PE11", "PE12"],
    ["PD2",  "PD3",  "PD4",  "PD5"],
    ["PD6",  "PD7",  "PB3",  "PB5"],
]

motor_signals = ["R_PWM", "L_PWM", "R_EN", "L_EN"]

pin_cursor = 1

for idx, pins in enumerate(motor_gpio):
    motor = Part(
        "Connector_Generic",
        "Conn_01x06",
        value=f"MOTOR_{idx+1}",
        footprint="Connector_PinSocket_2.54mm:PinSocket_1x06_P2.54mm_Vertical"
    )

    for i, sig in enumerate(motor_signals):
        net = Net(f"{sig}_M{idx+1}")
        stm32[pin_cursor] += net
        motor[i+1] += net
        pin_cursor += 1

    VCC += motor[5]
    GND += motor[6]

# =====================================================
# ENCODER HEADER (4x FEMALE 4 PIN)
# =====================================================
encoder_pins = [
    ("PA0", "PA1"),
    ("PA2", "PA3"),
    ("PA4", "PA5"),
    ("PA6", "PA7"),
]

for idx, (a, b) in enumerate(encoder_pins):
    enc = Part(
        "Connector_Generic",
        "Conn_01x04",
        value=f"ENCODER_{idx+1}",
        footprint="Connector_PinSocket_2.54mm:PinSocket_1x04_P2.54mm_Vertical"
    )

    netA = Net(a)
    netB = Net(b)

    stm32[pin_cursor] += netA
    enc[1] += netA
    pin_cursor += 1

    stm32[pin_cursor] += netB
    enc[2] += netB
    pin_cursor += 1

    VCC += enc[3]
    GND += enc[4]

# =====================================================
# GENERATE NETLIST
# =====================================================
generate_netlist(file_="hasil_motor.net")
print("🎉 SUKSES: hasil_motor.net berhasil dibuat")
