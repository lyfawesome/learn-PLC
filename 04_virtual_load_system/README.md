# 04 Virtual Load System

This exercise replaces unavailable industrial hardware with two local C++ programs.

- `virtual_controller.cpp` simulates a controller that publishes 16 force and displacement channels.
- `virtual_visualization_client.cpp` simulates the data-receiving part of a future 3D visualization application.

The programs communicate over TCP at `127.0.0.1:9200`. The controller sends one text line every 20 ms, which is 50 updates per second.

Each line has this shape:

```text
seq=42;time_ms=820;force_N=[...16 values...];displacement_mm=[...16 values...]
```

- `seq` is a frame sequence number. A visualization program can discard an older frame if a newer one has already arrived.
- `time_ms` is the elapsed time since the virtual controller started.
- `force_N` contains 16 simulated force values in newtons.
- `displacement_mm` contains 16 simulated displacement values in millimeters.

Build all examples first:

```bat
scripts\build_mingw.bat
```

Open two terminals. Start the virtual controller first:

```bat
build\virtual_controller.exe
```

Then start the visualization client:

```bat
build\virtual_visualization_client.exe
```

The client prints 10 complete snapshots and exits. The virtual controller detects the disconnect and exits as well.

This is intentionally not EtherCAT, ADS, or OPC UA. It is a small TCP learning model for the data path that a future OPC UA client will use: receive timestamped sensor values without participating in the real-time control loop.
