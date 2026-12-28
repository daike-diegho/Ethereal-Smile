# Ethereal-Smile
The official repository of the Ethereal Smile, by Diegho P.C. - This is a DHD-XS initiative.

# Configuring the kernel for RP (Raspbery Pi [pico])
#1 -> sudo apt install -y cmake gcc-arm-none-eabi libnewlib-arm-none-eabi build-essential git python3
#2 -> mkdir -p ~/sdk
#3 -> cd ~/sdk
#4 -> git clone https://github.com/raspberrypi/pico-sdk.git
#5 -> cd pico-sdk
#6 -> git submodule update --init

# Useful oneliners for kernel CLI usage
### $0x00: extract the folder structure using solely native tools
    find . -print | sed -e 's;[^/]*/;|____;g;s;____|; |;g'

# Picotool to Raspbery Command
    picotool load EtherealSmile.uf2 -f

### Technical References

[1] STMicroelectronics, "VL53L0X API Software Expansion," stsw-img005, Rev. 4, 2020. [Online]. Available: [STMicroelectronics Official Portal](https://st.com).

*Note: This repository references the official documentation `stsw-img005.pdf` for instructional clarity, technical formality, and academic purposes. Users seeking to implement the official API in full compliance with the license agreement and the active FlightSense™ technology patent are directed to the official download page via the link above.*
