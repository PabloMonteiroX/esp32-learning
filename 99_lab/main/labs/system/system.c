#include <stdio.h>

#include "system.h"

#include "esp_chip_info.h"
#include "esp_clk_tree.h"
#include "esp_flash.h"
#include "esp_heap_caps.h"
#include "esp_idf_version.h"
#include "esp_mac.h"
#include "esp_system.h"

/*----------------------------------------------------------
 * Constants
 *---------------------------------------------------------*/

#define BYTES_PER_KB      1024UL
#define HZ_PER_MHZ        1000000UL
#define MAC_ADDRESS_SIZE  6

/*----------------------------------------------------------
 * Header / Footer
 *---------------------------------------------------------*/

static void printHeader(void)
{
    printf("\n");
    printf("============================================================\n");
    printf("              ESP32-S3 ENGINEERING LAB\n");
    printf("============================================================\n");
}

static void printFooter(void)
{
    printf("\n");
    printf("============================================================\n");
    printf("              SYSTEM LAB COMPLETED SUCCESSFULLY\n");
    printf("============================================================\n");
    printf("\n");
}

/*----------------------------------------------------------
 * Project
 *---------------------------------------------------------*/

static void printProject(void)
{
    printf("Project        : 99_lab\n");
}

static void printIdfVersion(void)
{
    printf("ESP-IDF        : %s\n", esp_get_idf_version());
}

static void printProjectSection(void)
{
    printf("\n");
    printf("Project\n");
    printf("------------------------------------------------------------\n");

    printProject();
    printIdfVersion();
}

/*----------------------------------------------------------
 * Chip
 *---------------------------------------------------------*/

static void printChipInfo(void)
{
    esp_chip_info_t chip;

    esp_chip_info(&chip);

    printf("Chip           : ESP32-S3\n");
    printf("Revision       : %d\n", chip.revision);
    printf("CPU Cores      : %d\n", chip.cores);
}

static void printCpuFrequency(void)
{
    uint32_t cpuFreqHz = 0;

    if (esp_clk_tree_src_get_freq_hz(
            SOC_MOD_CLK_CPU,
            ESP_CLK_TREE_SRC_FREQ_PRECISION_CACHED,
            &cpuFreqHz) == ESP_OK)
    {
        printf("CPU Frequency  : %lu MHz\n",
               cpuFreqHz / HZ_PER_MHZ);
    }
}

static void printChipSection(void)
{
    printf("\n");
    printf("Chip\n");
    printf("------------------------------------------------------------\n");

    printChipInfo();
    printCpuFrequency();
}

/*----------------------------------------------------------
 * Features
 *---------------------------------------------------------*/

static void printChipFeatures(void)
{
    esp_chip_info_t chip;

    esp_chip_info(&chip);

    if (chip.features & CHIP_FEATURE_WIFI_BGN)
    {
        printf("WiFi           : Yes\n");
    }

    if (chip.features & CHIP_FEATURE_BT)
    {
        printf("Bluetooth      : Yes\n");
    }

    if (chip.features & CHIP_FEATURE_BLE)
    {
        printf("BLE            : Yes\n");
    }
}

static void printFeatureSection(void)
{
    printf("\n");
    printf("Features\n");
    printf("------------------------------------------------------------\n");

    printChipFeatures();
}

/*----------------------------------------------------------
 * Memory
 *---------------------------------------------------------*/

static void printFlashMemory(void)
{
    uint32_t flashSize = 0;

    if (esp_flash_get_size(NULL, &flashSize) == ESP_OK)
    {
        printf("Flash          : %lu MB\n",
               flashSize / (BYTES_PER_KB * BYTES_PER_KB));
    }
}

static void printHeapMemory(void)
{
    printf("Free Heap      : %lu KB\n",
           esp_get_free_heap_size() / BYTES_PER_KB);
}

static void printMemorySection(void)
{
    printf("\n");
    printf("Memory\n");
    printf("------------------------------------------------------------\n");

    printFlashMemory();
    printHeapMemory();
}

/*----------------------------------------------------------
 * Identification
 *---------------------------------------------------------*/

static void printMacAddress(void)
{
    uint8_t mac[MAC_ADDRESS_SIZE];

    esp_read_mac(mac, ESP_MAC_WIFI_STA);

    printf("MAC Address    : %02X:%02X:%02X:%02X:%02X:%02X\n",
           mac[0],
           mac[1],
           mac[2],
           mac[3],
           mac[4],
           mac[5]);
}

static void printIdentificationSection(void)
{
    printf("\n");
    printf("Identification\n");
    printf("------------------------------------------------------------\n");

    printMacAddress();
}

/*----------------------------------------------------------
 * System Lab
 *---------------------------------------------------------*/

void systemLab(void)
{
    printHeader();

    printProjectSection();
    printChipSection();
    printFeatureSection();
    printMemorySection();
    printIdentificationSection();

    printFooter();
}
