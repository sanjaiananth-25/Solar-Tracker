# Solar Tracker

> **Project/file mismatch:** The included `_solar_tracker.ino` source is a desktop C++ digital clock and stopwatch program. It does not contain solar-tracking or Arduino/ESP32 code. The repository name is retained from the original project folder; this README describes the source that is actually present.

## Features

- Digital clock display using UTC converted to a fixed UTC+05:30 offset (IST).
- Stopwatch that runs for a duration entered as hours, minutes, and seconds.
- Console menu for selecting clock, stopwatch, or exit.

## Requirements

- A C++ compiler with C++11 or later support.
- A terminal/console. The program clears the screen using `cls` on Windows and `clear` on other platforms.

## Build and run

The source file has an `.ino` extension but is ordinary desktop C++. With GCC:

```sh
g++ -std=c++11 -x c++ _solar_tracker.ino -o clock
./clock
```

On Windows, run the generated `clock.exe` from Command Prompt or PowerShell. Use your compiler's equivalent command if you use MSVC or another toolchain.

## Notes

The clock applies a fixed UTC+05:30 offset and does not use daylight-saving or local time-zone rules. To document an actual solar tracker, replace the source or update the project contents first.


## Clock rollover limitation

`digitalClock()` adjusts the hour and minute for IST but prints the UTC day, month and year. For example, at 20:00 UTC the clock displays 01:30 IST with the previous calendar date. The stopwatch uses a separate monotonic clock (`steady_clock`) to measure elapsed time.
