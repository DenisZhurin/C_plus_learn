# sudo apt install python3 python3-venv
# python3 -m venv modbus-env
# source modbus-env/bin/activate
# pip install pymodbus
# touch mock_plc.py
# python3 mock_plc.py 

from pymodbus.server import StartTcpServer
from pymodbus.datastore import (
    ModbusServerContext,
    ModbusDeviceContext,
    ModbusSequentialDataBlock
)

# Create simulated PLC memory
device = ModbusDeviceContext(
    di=ModbusSequentialDataBlock(1, [0]*100),
    co=ModbusSequentialDataBlock(1, [0]*100),
    hr=ModbusSequentialDataBlock(1, [1450, 350, 250]),
    ir=ModbusSequentialDataBlock(1, [100, 200, 300])
)

context = ModbusServerContext(
    devices={1: device},
    single=False
)

print("Mock PLC running on port 5020")

StartTcpServer(
    context=context,
    address=("127.0.0.1", 502)
)

# Int tests
# -> app