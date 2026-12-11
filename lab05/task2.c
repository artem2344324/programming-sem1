#include <stdint.h>
#include <stdio.h>
#include <windows.h>

#define BIT_CONFIG 0U
#define BIT_LOCK   8U
#define BIT_MODE   16U
#define BIT_STATUS 12U

void print_binary32(uint32_t value) {
    for (int i = 31; i >= 0; i--) {
        putchar(((value >> i) & 1U) ? '1' : '0');
        if (i % 4 == 0 && i != 0) {
            putchar(' ');
        }
    }
}

void configure_register(uint32_t *reg) {
    if (reg == NULL) {
        return;
    }

    *reg |= (1U << BIT_CONFIG);

    *reg &= ~(1U << BIT_LOCK);

    *reg ^= (1U << BIT_MODE);
}

int check_status_flag(const uint32_t *reg, uint8_t bit_pos) {
    if (reg == NULL || bit_pos >= 32U) {
        return -1;
    }

    return (int)((*reg >> bit_pos) & 1U);
}

int main(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    uint32_t hw_reg = (1U << BIT_LOCK) | (1U << BIT_STATUS) | (1U << BIT_MODE);

    printf("До модифікації:\n");
    printf("  HEX: 0x%08X\n", hw_reg);
    printf("  BIN: ");
    print_binary32(hw_reg);
    printf("\n  Біт %u (статус): %d\n\n", BIT_STATUS, check_status_flag(&hw_reg, BIT_STATUS));

    configure_register(&hw_reg);

    printf("Після модифікації (біт 0 = 1, біт 8 = 0, біт 16 інвертовано):\n");
    printf("  HEX: 0x%08X\n", hw_reg);
    printf("  BIN: ");
    print_binary32(hw_reg);
    printf("\n  Біт %u (статус): %d\n", BIT_STATUS, check_status_flag(&hw_reg, BIT_STATUS));

    configure_register(NULL);

    return 0;
}