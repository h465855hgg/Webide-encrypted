#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <ctime>

#include "../app/src/main/cpp/vm_defs.h"

// Encryption Tool with Chaos VM Support

// Simulation of VM State
uint8_t R[4] = {0, 0, 0, 0};

void emit_byte(std::ofstream& out, uint8_t byte) {
    out.put((char)byte);
}

void emit_op(std::ofstream& out, uint8_t op) {
    emit_byte(out, op);
}

void emit_imm(std::ofstream& out, uint8_t imm) {
    emit_byte(out, imm);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << std::endl;
        return 1;
    }

    std::ifstream infile(argv[1], std::ios::binary);
    if (!infile) {
        std::cerr << "Error opening input file: " << argv[1] << std::endl;
        return 1;
    }

    std::ofstream outfile(argv[2], std::ios::binary);
    if (!outfile) {
        std::cerr << "Error opening output file: " << argv[2] << std::endl;
        return 1;
    }

    std::srand(std::time(nullptr));
    
    // 1. Initialize Registers with Random Keys
    // We emit instructions to load these keys into the VM
    for (int i = 0; i < 4; i++) {
        R[i] = std::rand() % 256;
        
        // OP_MOV_IMM: R[i] = imm
        emit_op(outfile, VM::OP_MOV_IMM);
        emit_byte(outfile, i); // Register Index
        emit_imm(outfile, R[i]); // Immediate Value
    }

    // 2. Process File
    char c;
    int byte_count = 0;
    while (infile.get(c)) {
        uint8_t plain = (uint8_t)c;
        
        // Occasionally insert junk/obfuscation instructions
        // This makes the bytecode stream unpredictable
        if (std::rand() % 5 == 0) { // 20% chance
            int type = std::rand() % 3;
            int rx = std::rand() % 4;
            int ry = std::rand() % 4;
            
            if (type == 0) {
                // OP_ADD_REG R[rx] += R[ry]
                emit_op(outfile, VM::OP_ADD_REG);
                emit_byte(outfile, rx);
                emit_byte(outfile, ry);
                R[rx] = (R[rx] + R[ry]) & 0xFF;
            } else if (type == 1) {
                // OP_XOR_REG R[rx] ^= R[ry]
                emit_op(outfile, VM::OP_XOR_REG);
                emit_byte(outfile, rx);
                emit_byte(outfile, ry);
                R[rx] = (R[rx] ^ R[ry]) & 0xFF;
            } else {
                // OP_SBOX_SUB R[rx] = SBOX[R[rx]]
                emit_op(outfile, VM::OP_SBOX_SUB);
                emit_byte(outfile, rx);
                R[rx] = VM::SBOX[R[rx]];
            }
        }

        // Calculate Mask
        uint8_t mask = R[0] ^ R[1] ^ R[2] ^ R[3];
        uint8_t cipher = plain ^ mask;
        
        // Emit Decrypt Block Opcode
        emit_op(outfile, VM::OP_DECRYPT_BLOCK);
        emit_byte(outfile, cipher);
        
        // Side Effects (Must match Native VM)
        R[0] = (R[0] + cipher) & 0xFF;
        R[1] = (R[1] ^ R[0]) & 0xFF;
        R[2] = VM::SBOX[R[2]];
        R[3] = VM::SBOX[(R[3] + 1) & 0xFF];

        byte_count++;
    }

    emit_op(outfile, VM::OP_HALT);

    std::cout << "Encrypted " << byte_count << " bytes with Chaos VM." << std::endl;
    infile.close();
    outfile.close();

    return 0;
}
