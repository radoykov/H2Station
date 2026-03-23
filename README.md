# ARH2

## Software managing multiple decentralized hydrogen stations.

This code implements intelligent system that produces hydrogen using the greenest possible energy sources.
The stations can significantly reduce CO₂ emissions, especially for heavy-duty vehicles.
Some of main advantages are modularity, scalability and multi-controllability.
Due to absence of real stations the program will be able to create virtual ones based on assigned properties.
This will give us status of the machines as well as full data needed to be analyzed.

## Deep dive into code

Station uses electrolysis to produce green fuel, which is divided into multiple PEM(Proton Exchange Membrane)
cells. We use PEM because it is the most efficient and deployable green hydrogen technology available today.
Station operates using pure water and the national power grid, deciding when to work to utilize renewable
energy as much as possible. Also, can run on direct multiple renewable energy sources - solar, wind, water.

***Two modules so far.***

### Engine

This is the most important and complicated net in the app.
It has to control the hardware - using properties of the machine and current energy sources. Inspecting for breakdown
and if noticed any, immediately stop production or stop the specific part. Report the errors, state, data to upper layer
that is going to show it to the person it concerns (microservices).

#### Engine Modules
1. Core, control logic, security management  → control and guaranteed that machine works properly
2. Maintenance → here authorized users must request and receive permission(from core) before performing any maintenance on the machine

There are 2 types of human interfere :
1) request/permission → engine knows what have been changed 
2) unpredicted(ONLY IN VIRTUAL MACHINE) → water/cooling liquid adding, 
3) on other threat we can access directly hal (ONLY FOR SIMULATION) to trigger problems and anticipate engine to respond

### Hardware

Recreating real low-level functions. They give data as it shall be in real live. Demonstrating the system behavior in
critical situation we added corrupted data passed to engine.

Additional AI tools for foreshadowing will be added ...

## The machine will use firstly only grid power and then can use net metering(use some green resources somewhere else)

In the real machine, instead of symulation in hardware will be Modbus communication.
And when initializing objects will pass configuration (ip, modbus ips ...) in our case we pass hardware elements data.

![img.png](img.png)
### If something bug we will see it in the data, and won't block the whole thread.

in JSON data that repeats MUST be the same , in reality this will be other things

## Each module is going to be run one single thread, achieving fast and efficient data calculation and transaction.

Using my custom sheduler the functions have to be non-blocking.

TESTS:
-- Testing by hand hardware modules interaction between each other.