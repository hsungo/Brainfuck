![C](https://img.shields.io/badge/Language-C-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey.svg)
![License](https://img.shields.io/badge/License-MIT-green.svg)

# Brainfuck Interpreter in C

A Brainfuck interpreter implemented in C. 

```
brainfuck/
├── main.c
├── asset/              
│   ├── helloworld.bf
│   ├── rot13.bf        
│   ├── squares.bf
│   ├── tictoctoe.bf    
│   └── xmastree.bf     
├── Makefile            
└── README.md          
```

## 🖥️ VM Specification
- **Cell Size:** 8-bit (0-255).
- **Tape Size:** 30,000 cells.
- **Data Pointer Behavior:** Circular

## 🛠️ Instruction Set
| Cmd | C Logic | Description |
|:---:|:---|:---|
| `>` | `dp++` | Move pointer right |
| `<` | `dp--` | Move pointer left |
| `+` | `++*dp` | Increment cell value |
| `-` | `--*dp` | Decrement cell value |
| `.` | `putchar` | Output ASCII character |
| `,` | `getchar` | Input character (normalized) |
| `[` | `jump` | Jump to `]` if `*dp == 0` |
| `]` | `jump` | Jump to `[` if `*dp != 0` |

## Getting Started

### Building
* #### Get `.exe` file
```bash
git clone https://github.com/hsungo/Brainfuck.git
cd Brainfuck
make build
```
* #### Brainfuck Usage
> Put `.bf` file into `asset/` folder and modify Makefile
```bash
make hw # print Hello, World!

make rot # rotate by 13 places(keyboard input required)

make sqr # print square numbers up to 10,000

make ttt # tic-toc-toe game(keyboard input required)

make xmt # print Christmas tree(keyboard input required)

make <game_name> # play the game put in assest/
```