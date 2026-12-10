#include <cgif.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void test_excessive_global_palette(void) {
    printf("Testing excessive global palette rejection...\n");
    
    CGIF_Config config;
    memset(&config, 0, sizeof(CGIF_Config));
    config.width = 100;
    config.height = 100;
    config.numGlobalPaletteEntries = 65535;
    config.path = "/tmp/test_dos.gif";
    config.pGlobalPalette = malloc(65535 * 3);
    memset(config.pGlobalPalette, 0, 65535 * 3);
    
    CGIF* gif = cgif_newgif(&config);
    assert(gif == NULL);
    
    free(config.pGlobalPalette);
    printf("  PASS: Excessive global palette rejected\n");
}

void test_valid_palette(void) {
    printf("Testing valid 256-color palette...\n");
    
    CGIF_Config config;
    memset(&config, 0, sizeof(CGIF_Config));
    config.width = 100;
    config.height = 100;
    config.numGlobalPaletteEntries = 256;
    config.path = "/tmp/test_valid.gif";
    config.pGlobalPalette = malloc(256 * 3);
    memset(config.pGlobalPalette, 0, 256 * 3);
    
    CGIF* gif = cgif_newgif(&config);
    assert(gif != NULL);
    
    cgif_close(gif);
    free(config.pGlobalPalette);
    printf("  PASS: Valid 256-color palette accepted\n");
}

int main(void) {
    test_excessive_global_palette();
    test_valid_palette();
    printf("\n✅ All DoS prevention tests passed!\n");
    return 0;
}
