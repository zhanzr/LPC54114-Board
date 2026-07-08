Project skelton for LPC54114 Board.

# Adapted for ARMClang V6.24

# Cortex M0+ scatter file is not verified.

Cortex M4 96 MHz
## dhrystone

### Flash
ARMCLANG 6.24
#### With FPU
```
-Omax
2K performance run parameters for coremark.
CoreMark Size    : 666
Total ticks      : 41715
Total time (secs): 41.715000
Iterations/Sec   : 239.721923
Iterations       : 10000
Compiler version : GCCClang 20.0.0git
Compiler flags   : -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar
Memory location  : STACK
seedcrc          : 0xe9f5
[0]crclist       : 0xe714
[0]crcmatrix     : 0x1fd7
[0]crcstate      : 0x8e3a
[0]crcfinal      : 0x988c
Correct operation validated. See readme.txt for run and reporting rules.
CoreMark 1.0 : 239.721923 / GCCClang 20.0.0git -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar / STACK
```

### SRAMX
ARMCLANG 6.24
#### With FPU
```
-Omax
2K performance run parameters for coremark.
CoreMark Size    : 666
Total ticks      : 29907
Total time (secs): 29.907000
Iterations/Sec   : 334.369880
Iterations       : 10000
Compiler version : GCCClang 20.0.0git
Compiler flags   : -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar
Memory location  : STACK
seedcrc          : 0xe9f5
[0]crclist       : 0xe714
[0]crcmatrix     : 0x1fd7
[0]crcstate      : 0x8e3a
[0]crcfinal      : 0x988c
Correct operation validated. See readme.txt for run and reporting rules.
CoreMark 1.0 : 334.369880 / GCCClang 20.0.0git -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar / STACK
```
