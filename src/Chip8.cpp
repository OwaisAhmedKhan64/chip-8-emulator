#include "Chip8.hpp"
#include <fstream>

Chip8::Chip8()
{
    initialize();
}

void Chip8::initialize()
{
    pc = START_ADDRESS;
    I = 0x000;
    sp = 0x0;
    delayTimer = 0x00;
    soundTimer = 0x00;

    for (int i = 0; i < MEMORY_SIZE; i++)
    {
        memory[i] = 0x00;
    }

    uint8_t fontset[FONTSET_SIZE] =
    {
        0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
        0x20, 0x60, 0x20, 0x20, 0x70, // 1
        0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
        0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
        0x90, 0x90, 0xF0, 0x10, 0x10, // 4
        0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
        0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
        0xF0, 0x10, 0x20, 0x40, 0x40, // 7
        0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
        0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
        0xF0, 0x90, 0xF0, 0x90, 0x90, // A
        0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
        0xF0, 0x80, 0x80, 0x80, 0xF0, // C
        0xE0, 0x90, 0x90, 0x90, 0xE0, // D
        0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
    };

    for (int i = 0; i < FONTSET_SIZE; i++)
    {
        memory[FONTSET_START_ADDRESS + i] = fontset[i];
    }

    for (int i = 0; i < REGISTER_COUNT; i++)
    {
        V[i] = 0x00;
    }

    for (int i = 0; i < STACK_SIZE; i++)
    {
        stack[i] = 0x0000;
    }

    for (int i = 0; i < DISPLAY_WIDTH * DISPLAY_HEIGHT; i++)
    {
        display[i] = 0x00;
    }

    for (int i = 0; i < KEYPAD_SIZE; i++)
    {
        keypad[i] = 0x00;
    }

    std::random_device rd;
    randomEngine.seed(rd());
    randomByte = std::uniform_int_distribution<uint8_t>(0, 255);

    keyPressed = -1;
}

bool Chip8::loadProgram(const std::string& filename)
{
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    
    if (!file.is_open())
    {
        return false;
    }
    
    std::streampos size = file.tellg();
    const std::size_t MAX_SIZE = MEMORY_SIZE - START_ADDRESS;

    if (size <= 0 || size > MAX_SIZE)
    {
        file.close();
        return false;
    }

    file.seekg(0, std::ios::beg);
    file.read(reinterpret_cast<char*>(&memory[START_ADDRESS]), size);
    
    if (!file)
    {
        return false;
    }

    return true;
}


void Chip8::cycle()
{
    uint16_t opcode = (memory[pc] << 8) | memory[pc + 1];

    pc += 2;

    uint8_t X = (opcode & 0x0F00) >> 8;
    uint8_t Y = (opcode & 0x00F0) >> 4;
    uint8_t N = opcode & 0x000F;
    uint8_t NN = opcode & 0x00FF;
    uint16_t NNN = opcode & 0x0FFF;

    uint8_t opCategory = (opcode & 0xF000) >> 12;

    switch (opCategory)
    {
        case 0x0:
        {
            switch (NN)
            {
                case 0xE0:
                {
                    for (int i = 0; i < DISPLAY_WIDTH * DISPLAY_HEIGHT; i++)
                    {
                        display[i] = 0x00;
                    }
                    break;
                }
                
                case 0xEE:
                {
                    if (sp > 0)
                    {
                        sp--;
                        pc = stack[sp];
                    }
                }
                break;
            }
            break;
        }

        case 0x1:
        {
            pc = NNN;
            break;
        }

        case 0x2:
        {
            if (sp < STACK_SIZE)
            {
                stack[sp] = pc;
                pc = NNN;
                sp++;
            }
            break;
        }

        case 0x3:
        {
            if (V[X] == NN)
            {
                pc += 2;
            }
            break;
        }

        case 0x4:
        {
            if (V[X] != NN)
            {
                pc += 2;
            }
            break;
        }

        case 0x5:
        {
            if (N == 0x0)
            {
                if (V[X] == V[Y])
                {
                    pc += 2;
                }
            }
            break;
        }

        case 0x6:
        {
            V[X] = NN;
            break;
        }

        case 0x7:
        {
            V[X] += NN;
            break;
        }

        case 0x8:
        {
            switch (N)
            {
                case 0x0:
                {
                    V[X] = V[Y];
                    break;
                }

                case 0x1:
                {
                    V[X] |= V[Y];
                    V[0xF] = 0;
                    break;
                }

                case 0x2:
                {
                    V[X] &= V[Y];
                    V[0xF] = 0;
                    break;
                }

                case 0x3:
                {
                    V[X] ^= V[Y];
                    V[0xF] = 0;
                    break;
                }

                case 0x4:
                {
                    uint16_t sum = V[X] + V[Y];

                    V[X] = sum & 0xFF;

                    if (sum > 0xFF)
                    {
                        V[0xF] = 1;
                    }
                    else
                    {
                        V[0xF] = 0;
                    }

                    break;
                }

                case 0x5:
                {
                    uint8_t flag;

                    if (V[X] >= V[Y])
                    {
                        flag = 1;
                    }
                    else
                    {
                        flag = 0;
                    }

                    V[X] = V[X] - V[Y];
                    V[0xF] = flag;
                    break;
                }

                case 0x6:
                {
                    V[0xF] = V[Y] & 0x01;

                    if (X != 0xF)
                    {
                        // V[X] >>= 1;
                        V[X] = V[Y] >> 1;
                    }
                    
                    break;
                }

                case 0x7:
                {
                    uint8_t flag;
                    
                    if (V[Y] >= V[X])
                    {
                        flag = 1;
                    }
                    else
                    {
                        flag = 0;
                    }

                    V[X] = V[Y] - V[X];
                    V[0xF] = flag;
                    break;
                }

                case 0xE:
                {
                    V[0xF] = (V[Y] & 0x80) >> 7;

                    if (X != 0xF)
                    {
                        // V[X] <<= 1;
                        V[X] = V[Y] << 1;
                    }
                    
                    break;
                }
            }
            break;
        }

        case 0x9:
        {
            if (N == 0x0)
            {
                if (V[X] != V[Y])
                {
                    pc += 2;
                }
            }
            break;
        }

        case 0xA:
        {
            I = NNN;
            break;
        }

        case 0xB:
        {
            pc = NNN + V[0];
            break;
        }

        case 0xC:
        {
            V[X] = randomByte(randomEngine) & NN;
            break;
        }

        case 0xD:
        {
            if (hasDrawnThisFrame)
            {
                pc -= 2;
                break;
            }

            hasDrawnThisFrame = true;

            int x = V[X] % DISPLAY_WIDTH;
            int y = V[Y] % DISPLAY_HEIGHT;

            V[0xF] = 0;

            for (int row = 0; row < N; row++)
            {
                uint8_t spriteByte = memory[I + row];

                if (y + row >= DISPLAY_HEIGHT)
                {
                    break;
                }

                for (int col = 0; col < 8; col++)
                {
                    if (x + col >= DISPLAY_WIDTH)
                    {
                        break;
                    }
                    
                    uint8_t state = spriteByte & (0x80 >> col);
                    
                    if (state != 0)
                    {
                        int pixelIndex = (x + col) + ((y + row) * DISPLAY_WIDTH);

                        if (display[pixelIndex] != 0x00)
                        {
                            V[0xF] = 1;
                        }
                        display[pixelIndex] ^= 0xFF;
                    }
                }
            }
            break;
        }

        case 0xE:
        {
            switch (NN)
            {
                case 0x9E:
                {
                    if (keypad[V[X]] != 0)
                    {
                        pc += 2;
                    }
                    break;
                }

                case 0xA1:
                {
                    if (keypad[V[X]] == 0)
                    {
                        pc += 2;
                    }
                    break;
                }
            }
            break;
        }

        case 0xF:
        {
            switch (NN)
            {
                case 0x07:
                {
                    V[X] = delayTimer;
                    break;
                }

                case 0x0A:
                {
                    if (keyPressed == -1)
                    {
                        for (uint8_t i = 0; i < KEYPAD_SIZE; i++)
                        {
                            if (keypad[i] != 0)
                            {
                                keyPressed = i;
                                break;
                            }
                        }
                        pc -= 2;
                    }
                    else if (keypad[keyPressed] == 0x00)
                    {
                        V[X] = keyPressed;
                        keyPressed = -1;
                    }
                    else
                    {
                        pc -= 2;
                    }
                    break;
                }

                case 0x15:
                {
                    delayTimer = V[X];
                    break;
                }

                case 0x18:
                {
                    soundTimer = V[X];
                    break;
                }
                
                case 0x1E:
                {
                    I += V[X];
                    break;
                }

                case 0x29:
                {
                    I = FONTSET_START_ADDRESS + ((V[X] & 0x0F) * 5);
                    break;
                }

                case 0x33:
                {
                    if (I + 2 < MEMORY_SIZE)
                    {
                        memory[I] = V[X] / 100;
                        memory[I + 1] = (V[X] / 10) % 10;
                        memory[I + 2] = V[X] % 10;
                    }
                    break;
                }

                case 0x55:
                {
                    for (int i = 0; i <= X; i++)
                    {
                        if (I < MEMORY_SIZE)
                        {
                            memory[I] = V[i];
                            I++;
                        }
                        else
                        {
                            break;
                        }
                    }
                    break;
                }

                case 0x65:
                {
                    for (int i = 0; i <= X; i++)
                    {
                        if (I < MEMORY_SIZE)
                        {
                            V[i] = memory[I];
                            I++;
                        }
                        else
                        {
                            break;
                        }
                    }
                    break;
                }
            }    
            break;
        }

        default:
        {
            break;
        }
    }
}

void Chip8::decrementTimers()
{
    hasDrawnThisFrame = false;
    
    if (delayTimer > 0)
    {
        delayTimer--;
    }
    if (soundTimer > 0)
    {
        soundTimer--;
    }
}

uint8_t Chip8::getSoundTimer() const
{
    return soundTimer;
}