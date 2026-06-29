C:\Users\Admin\Desktop\pradnya>g++ demo.cpp -static -static-libgcc -static-libstdc++ -o demo.exe

C:\Users\Admin\Desktop\pradnya>demo.exe
Step 1
Step 2
Step 3
Welcome to Smart Parking System
Step 4
Time : 29/06/2026  17:32
Step 5
  +============================================+
  |      SMART PARKING SYSTEM                  |
  +============================================+
    1. Vehicle Entry        
    2. Vehicle Exit         
    3. View Slot Status     
    4. View Parked Vehicles  
    5. View Statistics       
    6. Exit                  
  Your choice: Step 6
1
You entered: 1
Press any key to continue . . . 

C:\Users\Admin\Desktop\pradnya>
C:\Users\Admin\Desktop\pradnya>g++ demo.cpp -static -static-libgcc -static-libstdc++ -o demo.exe

C:\Users\Admin\Desktop\pradnya>demo.exe
Welcome to Smart Parking System
Time (IST): 29/06/2026  17:34
  +============================================+
  |      SMART PARKING SYSTEM                  |
  +============================================+
    1. Vehicle Entry        
    2. Vehicle Exit         
    3. View Slot Status     
    4. View Parked Vehicles  
    5. View Statistics       
    6. Exit                  
  Your choice: 1

  Enter License Plate: mh055

  Select Vehicle Type:
  1. 2-Wheeler  (Rs.30/hr)
  2. Car        (Rs.60/hr)
  3. Truck      (Rs.120/hr)
  Your choice: 1
  +============================================+
  |     Vehicle Parked Successfully!           |
  +============================================+
  | Plate   : mh055
  | Type    : 2-Wheeler
  | Slot    : W0
  | Time    : 29/06/2026  17:34
  | Rate    : Rs.30/hr
  +============================================+
  |      SMART PARKING SYSTEM                  |
  +============================================+
    1. Vehicle Entry        
    2. Vehicle Exit         
    3. View Slot Status     
    4. View Parked Vehicles  
    5. View Statistics       
    6. Exit                  
  Your choice: 2 

  Enter License Plate to exit: 
  Vehicle '' not found!
  +============================================+^C
C:\Users\Admin\Desktop\pradnya>g++ demo.cpp -static -static-libgcc -static-libstdc++ -o demo.exe

C:\Users\Admin\Desktop\pradnya>demo.exe
Welcome to Smart Parking System
Time (IST): 29/06/2026  17:37
  +============================================+
  |      SMART PARKING SYSTEM                  |
  +============================================+
    1. Vehicle Entry        
    2. Vehicle Exit         
    3. View Slot Status     
    4. View Parked Vehicles  
    5. View Statistics       
    6. Exit                  
  Your choice: 1

  Enter License Plate: mh055

  Select Vehicle Type:
  1. 2-Wheeler  (Rs.30/hr)
  2. Car        (Rs.60/hr)
  3. Truck      (Rs.120/hr)
  Your choice: 1
  +============================================+
  |     Vehicle Parked Successfully!           |
  +============================================+
  | Plate   : mh055
  | Type    : 2-Wheeler
  | Slot    : W0
  | Time    : 29/06/2026  17:37
  | Rate    : Rs.30/hr
  +============================================+
  |      SMART PARKING SYSTEM                  |
  +============================================+
    1. Vehicle Entry        
    2. Vehicle Exit         
    3. View Slot Status     
    4. View Parked Vehicles  
    5. View Statistics       
    6. Exit                  
  Your choice: 2

  Enter License Plate to exit: mh055

  Actual minutes parked : 1 min
  Enter hours to simulate (0 = use real time): 2
  +============================================+
  |         Vehicle Exit Details               |
  +============================================+
  | Plate    : mh055
  | Slot     : W0
  | Type     : 2-Wheeler
  | Entry    : 17:37
  | Exit     : 17:38
  | Hours    : 2 hr(s)
  | Rate     : Rs.30/hr
  +------------------------------------------+
  | Fee      : Rs.60
  +------------------------------------------+
  +============================================+
  |      SMART PARKING SYSTEM            v     |
  +============================================+
    1. Vehicle Entry        
    2. Vehicle Exit         
    3. View Slot Status     
    4. View Parked Vehicles  
    5. View Statistics       
    6. Exit                  
  Your choice: 1

  Enter License Plate: mh033

  Select Vehicle Type:
  1. 2-Wheeler  (Rs.30/hr)
  2. Car        (Rs.60/hr)
  3. Truck      (Rs.120/hr)
  Your choice: 2
  +============================================+
  |     Vehicle Parked Successfully!           |
  +============================================+
  | Plate   : mh033
  | Type    : Car
  | Slot    : C0
  | Time    : 29/06/2026  17:38
  | Rate    : Rs.60/hr
  +============================================+
  |      SMART PARKING SYSTEM                  |
  +============================================+
    1. Vehicle Entry        
    2. Vehicle Exit         
    3. View Slot Status     
    4. View Parked Vehicles  
    5. View Statistics       
    6. Exit                  
  Your choice: 3

  Time (IST): 29/06/2026  17:38
  |          PARKING LOT STATUS                |
  | 2-Wheeler : [W0:  ][W1:  ][W2:  ][W3:  ][W4:  ] Free:5/5 |
  | Car       : [C0:XX][C1:  ][C2:  ][C3:  ]        Free:3/4 |
  | Truck     : [T0:  ][T1:  ][T2:  ]               Free:3/3 |
  [XX] = Occupied    [  ] = Free
  +============================================+
  |      SMART PARKING SYSTEM                  |
  +============================================+
    1. Vehicle Entry        
    2. Vehicle Exit         
    3. View Slot Status     
    4. View Parked Vehicles  
    5. View Statistics       
    6. Exit                  
  Your choice: 4
  +============================================+
  |       CURRENTLY PARKED VEHICLES            |
  +============================================+
  | Slot: C0  Plate: mh033  Type: Car  Entry: 17:38
  +============================================+
  +============================================+
  |      SMART PARKING SYSTEM                  |
  +============================================+
    1. Vehicle Entry        
    2. Vehicle Exit         
    3. View Slot Status     
    4. View Parked Vehicles  
    5. View Statistics       
    6. Exit                  
  Your choice: 5

  +============================================+
  |           PARKING STATISTICS               |
  +============================================+
  | Vehicles Served : 1
  | Total Revenue   : Rs.60
  +============================================+

  Rate Reference:
  +----------+---------+------+-------+--------+
  | Vehicle  | Rate/hr | 1 hr | 3 hrs | 8 hrs  |
  +----------+---------+------+-------+--------+
  | 2-Wheeler| Rs.30   |Rs.30 | Rs.90 | Rs.240 |
  | Car      | Rs.60   |Rs.60 |Rs.180 | Rs.480 |
  | Truck    | Rs.120  |Rs.120|Rs.360 | Rs.960 |
  +----------+---------+------+-------+--------+
  +============================================+
  |      SMART PARKING SYSTEM                  |
  +============================================+
    1. Vehicle Entry        
    2. Vehicle Exit         
    3. View Slot Status     
    4. View Parked Vehicles  
    5. View Statistics       
    6. Exit                  
  Your choice: 6

Thank you! Goodbye.

C:\Users\Admin\Desktop\pradnya>