-	Modbus conveyor
	- speed_conveyor:
		Main Set: func6: 0x0000
		Main Get: func3: 0x0000
		
	- all_object:
		Main Get: func3: 0x0001
	
	- magnetic_object:
		Main Get: func3: 0x0002
		
-	Profibus conveyor
	- speed_conveyor:
		Main Set: 0x00 LSB 0x01 MSB
		
	- all_object:
		Main Get: 0x00 LSB 0x01 MSB
	
	- magnetic_object:
		Main Get: 0x02 LSB 0x03 MSB
		
- 	Bluetooth conveyor
	- speed_conveyor:
		Main Set: S0965 toc do 0965
		
	- all_object:
		Main Get: GA000: GA0002	2all object
	
	- magnetic_object:
		Main Get: GM000: GM0001 1magnetic object
		
- 	Lora conveyor
	- speed_conveyor:
		Main Set: S0965 toc do 0965
		
	- all_object:
		Main Get: GA000: GA0002	2all object
	
	- magnetic_object:
		Main Get: GM000: GM0001 1magnetic object
	
-	Zigbee
	- speed_conveyor:
		Main Set: S965 toc do 0965 (khung giam 1 ki tu)
		
	- all_object:
		Main Get: G000: GA0002	2all object
		byte 0 va 1 la all_object byte 2 va 3 la magnetic_object (0 va 2 la byte cao)
	