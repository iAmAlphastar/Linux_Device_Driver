import RPi.GPIO as GPIO
import time

GPIO.setwarnings(False)
GPIO.setmode(GPIO.BCM)

RS = 26
E  = 19
D4 = 13
D5 = 6
D6 = 5
D7 = 20

for pin in [RS, E, D4, D5, D6, D7]:
    GPIO.setup(pin, GPIO.OUT)
    GPIO.output(pin, False)

def pulse():
    GPIO.output(E, False)
    time.sleep(0.002)
    GPIO.output(E, True)
    time.sleep(0.002)
    GPIO.output(E, False)
    time.sleep(0.002)

def write4(val):
    GPIO.output(D4, bool(val & 0x01))
    GPIO.output(D5, bool(val & 0x02))
    GPIO.output(D6, bool(val & 0x04))
    GPIO.output(D7, bool(val & 0x08))
    pulse()

def cmd(val):
    GPIO.output(RS, False)
    time.sleep(0.001)
    write4((val >> 4) & 0x0F)
    write4(val & 0x0F)
    time.sleep(0.005)

def data(val):
    GPIO.output(RS, True)
    time.sleep(0.001)
    write4((val >> 4) & 0x0F)
    write4(val & 0x0F)
    time.sleep(0.005)

print("Power cycle: unplug and replug 5V to LCD")
print("Then press Enter within 2 seconds...")
input()

time.sleep(0.05)
GPIO.output(RS, False)

write4(0x03)
time.sleep(0.005)
write4(0x03)
time.sleep(0.005)
write4(0x03)
time.sleep(0.005)
write4(0x02)
time.sleep(0.005)

cmd(0x28)
time.sleep(0.005)
cmd(0x0C)
time.sleep(0.005)
cmd(0x01)
time.sleep(0.005)
cmd(0x06)
time.sleep(0.005)

cmd(0x80)
for ch in "alphastar":
    data(ord(ch))

print("Check LCD now!")

try:
    while True:
        time.sleep(1)
except KeyboardInterrupt:
    GPIO.cleanup()
