
#include <gpiod.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char *argv[])
{
    unsigned int gpio = 26;

    if (argc == 3 && strcmp(argv[1], "--gpio") == 0) {
        char *end;
        unsigned long value = strtoul(argv[2], &end, 10);

        if (*end != '\0') {
            fprintf(stderr, "GPIO invalide\n");
            return EXIT_FAILURE;
        }
        gpio = (unsigned int)value;
    } else if (argc != 1) {
        fprintf(stderr, "Usage : %s [--gpio GPIO_ID]\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct gpiod_chip *chip = gpiod_chip_open("/dev/gpiochip0");
    if (!chip) {
        perror("gpiod_chip_open");
        return EXIT_FAILURE;
    }

    struct gpiod_line *line = gpiod_chip_get_line(chip, gpio);
    if (!line) {
        perror("gpiod_chip_get_line");
        gpiod_chip_close(chip);
        return EXIT_FAILURE;
    }

    if (gpiod_line_request_output(line, "esme-gpio-toggle", 0) < 0) {
        perror("gpiod_line_request_output");
        gpiod_chip_close(chip);
        return EXIT_FAILURE;
    }

    int state = 0;

    printf("GPIO %u : démarrage du clignotement\n", gpio);

    while (1) {
        sleep(1);
        state = !state;

        if (gpiod_line_set_value(line, state) < 0) {
            perror("gpiod_line_set_value");
            break;
        }
    }

    gpiod_line_release(line);
    gpiod_chip_close(chip);

    return EXIT_SUCCESS;
}
