# CSC-Final-Project
Self balancing interval tree meeting scheduler. Users can submit a proposed event with the format: ID YYYY-MM-DD HH:MM HH:MM and the program will automatically detect any conflicts with other events currently scheduled. 

Required files: cli.cpp, date_utils.h, event.h, interval.cpp, interval.h, scheduler.h, scheduler.cpp

To use, run: g++ -std=c++17 -O2 cli.cpp scheduler.cpp interval.cpp -o calendar
./calendar

List of commands: 
///////////////////////////////////////////////////////////////////////////
add <id> <date> <start> [<date>] <end> [force]
        add an event; rejected if it overlaps another unless 'force'
        e.g. add 1 2026-12-16 09:00 10:00
             add 2 2026-12-16 23:00 2026-12-17 01:00
  remove <id>                         remove an event
  conflicts <date> <start> [<date>] <end>
                                      list events overlapping a time range
  free <minutes> <date> <start> [<date>] <end>
                                      earliest free slot of that length
  list [<date>]                       list all events, or one day's events
  gen <n> [force]                     add n random events during 2027
  count                               number of events stored
  help                                show this message
  quit                                exit
///////////////////////////////////////////////////////////////////////////
This list can be seen again with the "help" command.
