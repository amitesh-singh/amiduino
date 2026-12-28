# making pcbs on linux

https://github.com/denvi/candle

- flatcam ev pro; https://github.com/MariusAdrian88/FlatCAM_Evo
  downloaded the binaries
- gSender - no, height map is missing
- candle

```

sudo apt install git cmake build-essential qtbase5-dev libqt5opengl5-dev \
  libqt5serialport5-dev qtscript5-dev qttools5-dev libqt5websockets5-dev \
  qtmultimedia5-dev

git clone https://github.com/Denvi/Candle.git
cd Candle
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$HOME/programs/Candle"
cmake --build . -j"$(nproc)"
cmake --install .

```
how to run:
```
 ./programs/Candle/candle
```