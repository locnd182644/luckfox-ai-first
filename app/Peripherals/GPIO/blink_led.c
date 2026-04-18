#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define GPIO_PIN        55
#define GPIO_EXPORT     "/sys/class/gpio/export"
#define GPIO_UNEXPORT   "/sys/class/gpio/unexport"
#define GPIO_DIRECTION  "/sys/class/gpio/gpio55/direction"
#define GPIO_VALUE      "/sys/class/gpio/gpio55/value"

static volatile int running = 1;

static void handle_signal(int sig)
{
	(void)sig;
	running = 0;
}

static int gpio_write_file(const char *path, const char *value)
{
	FILE *f = fopen(path, "w");

	if (!f) {
		perror(path);
		return -1;
	}
	fprintf(f, "%s", value);
	fclose(f);
	return 0;
}

int main(void)
{
	signal(SIGINT, handle_signal);
	signal(SIGTERM, handle_signal);

	if (gpio_write_file(GPIO_EXPORT, "55") < 0)
		return EXIT_FAILURE;

	if (gpio_write_file(GPIO_DIRECTION, "out") < 0)
		return EXIT_FAILURE;

	printf("Blinking LED on GPIO %d. Press Ctrl+C to stop.\n", GPIO_PIN);

	while (running) {
		gpio_write_file(GPIO_VALUE, "1");
		sleep(1);
		gpio_write_file(GPIO_VALUE, "0");
		sleep(1);
	}

	gpio_write_file(GPIO_VALUE, "0");
	gpio_write_file(GPIO_UNEXPORT, "55");

	printf("\nLED off. GPIO unexported.\n");
	return EXIT_SUCCESS;
}
