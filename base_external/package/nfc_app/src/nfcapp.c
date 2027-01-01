#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#include <semaphore.h>
#include <signal.h>
#include <linux_nfc_api.h>

#define DATA_STORE "/dev/aesdchar"
static sem_t tag_sem;
static nfc_tag_info_t g_tag_info;
volatile bool keep_running = true;
#define GPIO_BASE 512
#define BLUE_LED (GPIO_BASE + 17)
#define LED_ON  1
#define LED_OFF 0
#define MAX_TAGS    10

int gpio_write_file(const char *path, const char *value) {
    int fd = open(path, O_WRONLY);
    if (fd < 0) {
        return -1;
    }
    if (write(fd, value, strlen(value)) < 0) {
        close(fd);
        return -1;
    }
    close(fd);
    return 0;
}

int gpio_export(int pin) {
    char buf[16];
    snprintf(buf, sizeof(buf), "%d", pin);
    return gpio_write_file("/sys/class/gpio/export", buf);
}

int gpio_unexport(int pin) {
    char buf[16];
    snprintf(buf, sizeof(buf), "%d", pin);
    return gpio_write_file("/sys/class/gpio/unexport", buf);
}

int gpio_set_direction(int pin, const char *dir) {
    char path[64];
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%d/direction", pin);
    return gpio_write_file(path, dir);
}

int gpio_set_value(int pin, int value) {
    char path[64];
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%d/value", pin);
    return gpio_write_file(path, value ? "1" : "0");
}

void handle_signal(int signal_num) {

    if ((signal_num == SIGINT) || (signal_num == SIGTERM))
    {
        keep_running = false;
        sem_post(&tag_sem);
    }
}

void onTagArrival(nfc_tag_info_t *pTagInfo) {
    //printf("\n--- NFC Tag Detected ---\n");
    memcpy(&g_tag_info, pTagInfo, sizeof(nfc_tag_info_t));
    sem_post(&tag_sem);
    gpio_set_value(BLUE_LED, LED_ON);
}

void onTagDeparture(void) {
    //printf("--- NFC Tag Removed ---\n\n");
    gpio_set_value(BLUE_LED, LED_OFF);
}

int main(void) {
    struct sigaction sa;
    int datafd = 0;
    char hex_str[10];
    int offset = 0;
    nfcTagCallback_t tag_cb;
    tag_cb.onTagArrival = onTagArrival;
    tag_cb.onTagDeparture = onTagDeparture;

    gpio_export(BLUE_LED);
    usleep(100000);
    if (gpio_set_direction(BLUE_LED, "out") < 0){
        //printf("Failed to set GPIO direction. Check GPIO_BASE or root permissions.\n\r");
        return EXIT_FAILURE;
    }
    gpio_set_value(BLUE_LED, 0);

    // Configure the sigaction structure
    sa.sa_handler = handle_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;    // No special flags
    // Register handler for SIGINT
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        return EXIT_FAILURE;
    }
    // Register handler for SIGTERM
    if (sigaction(SIGTERM, &sa, NULL) == -1) {
        return EXIT_FAILURE;
    }

    sem_init(&tag_sem, 0, 0);

    datafd = open(DATA_STORE, O_RDWR);
    if (datafd < 0)
    {
        fprintf(stderr, "Failed to open device: %s (errno=%d)\n", strerror(errno), errno);
        return EXIT_FAILURE;
    }

    //printf("Initializing NXP NFC NCI stack...\n");
    if (nfcManager_doInitialize() != 0) {
        fprintf(stderr, "Failed to initialize NFC stack. Check /dev/pn544 permissions and libnfc-nci.conf.\n");
        return EXIT_FAILURE;
    }

    nfcManager_registerTagCallback(&tag_cb);
    nfcManager_enableDiscovery(DEFAULT_NFA_TECH_MASK, 1, 0, 0);

    //printf("Waiting for NFC tags (Press Ctrl+C to exit)...\n");

    while (keep_running) {
        sem_wait(&tag_sem);
        if (!keep_running) break;
        offset = 0;
        //printf("Tag Handle : 0x%X\n", g_tag_info.handle);
        //printf("Technology : 0x%X\n", g_tag_info.technology);
        //printf("Protocol   : 0x%X\n", g_tag_info.protocol);
        //printf("UID        : ");
        for (unsigned int i = 0; i < g_tag_info.uid_length; i++) {
            //printf("%02X ", (unsigned char)g_tag_info.uid[i]);

            if (offset < sizeof(hex_str) - 1)
            {
                offset += snprintf(hex_str + offset, sizeof(hex_str) - offset, "%02X", g_tag_info.uid[i]);
            }
        }
        //printf("\n");
        //printf("Saving tag's UID\n");
        if (offset < sizeof(hex_str) - 1) 
        {
            offset += snprintf(hex_str + offset, sizeof(hex_str) - offset, "\n");
        }
        write(datafd, hex_str, offset);
    }

    //printf("\nShutting down NFC stack...\n");
    nfcManager_disableDiscovery();
    nfcManager_deregisterTagCallback();
    nfcManager_doDeinitialize();
    close(datafd);
    sem_destroy(&tag_sem);
    gpio_set_value(BLUE_LED, 0);
    gpio_unexport(BLUE_LED);

    return EXIT_SUCCESS;
}
