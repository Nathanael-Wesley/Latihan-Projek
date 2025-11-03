# Moving Object in C

A simple C program that demonstrates object movement using ASCII graphics in the terminal.

## Features

- **Bouncing Ball Animation**: An object ('O') moves around the screen and bounces off the borders
- **Terminal Graphics**: Uses ANSI escape codes for cursor control and screen clearing
- **Non-blocking Input**: Press 'q' to quit at any time
- **Smooth Animation**: Adjustable speed with `usleep()`

## Compilation

### Using Make:
```bash
make
```

### Manual Compilation:
```bash
gcc -Wall -Wextra -std=c99 -o moving_object moving_object.c
```

## Running the Program

```bash
./moving_object
```

Or with Make:
```bash
make run
```

## Controls

- Press any key to start the animation
- Press `q` or `Q` to quit

## How It Works

1. **Screen Management**: Uses ANSI escape codes to clear screen and move cursor
2. **Border Drawing**: Creates a frame using '#' characters
3. **Object Movement**: The object moves diagonally and bounces off walls
4. **Direction Change**: When hitting a border, the direction (dx, dy) is reversed
5. **Non-blocking Input**: Uses `termios` and `fcntl` for keyboard detection without blocking

## Customization

You can modify these constants in the code:
- `WIDTH`: Screen width (default: 80)
- `HEIGHT`: Screen height (default: 20)
- `usleep(50000)`: Animation speed in microseconds (50ms default)

## Requirements

- GCC compiler
- Linux/Unix terminal with ANSI escape code support
- POSIX-compliant system (for termios.h)

## Clean Up

```bash
make clean
```

This removes the compiled executable.
