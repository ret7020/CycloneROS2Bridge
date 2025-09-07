# Standalone CycloneDDS with ROS2 integration

This is an example of how to bridge data from device without ROS2 (for example edge SoC, like LicheeRV Nano/Luckfox Pico) with not enough RAM for convenient work with ROS2 onboard. So, for data visualization via rviz you can send topics with required info from board to PC with ROS2+RVIZ.

### Building

Finally copy so libraries of cyclonedds from `build/cyclonedds-install/lib/` to `/usr/lib` on target board