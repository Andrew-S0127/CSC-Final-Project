# CSC-Final-Project
Self balancing interval tree meeting scheduler. Users can submit a proposed event with the format: ID YYYY-MM-DD HH:MM HH:MM and the program will automatically detect any conflicts with other events currently scheduled. 

Required files: cli.cpp, date_utils.h, event.h, interval.cpp, interval.h, scheduler.h, scheduler.cpp

To use, run: g++ -std=c++17 -O2 cli.cpp scheduler.cpp interval.cpp -o calendar
./calendar

List of commands: 

add ID YYYY-MM-DD HH:MM HH:MM -> adds an event

remove ID -> removes event

conflicts YYYY-MM-DD HH:MM HH:MM -> finds conflicts within the range

help -> lists more detailed descriptions/instructions for each command as well as additional commands.

Example: 

Interval tree calendar. Type 'help' for commands.

> add 1 2026-12-18 09:00 10:00

Added event 1

(checked against 0 events in 1.833 us)

> add 2 2026-12-18 10:00 11:00

Added event 2

(checked against 1 events in 3.25 us)

> add 3 2026-12-18 9:00 11:00

Rejected: conflicts with 2 event(s):

  #1  2026-12-18 09:00  ->  2026-12-18 10:00
  
  #2  2026-12-18 10:00  ->  2026-12-18 11:00
  
(checked against 2 events in 1.542 us) 
