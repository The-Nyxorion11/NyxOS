#include <stdint.h>

//conecta con el vga a su direccion de memoria

volatile uint16_t *vga_buffer = (volatile uint16_t *)0xB8000;

//pa limpiar todo bien UMAZING 
void vgaClearAll(){
	for(int i = 0; i <= 1999; i++){ vga_buffer[i] = (0x0F << 8) | ' '; }	
}



void vga_main(){
	vga_buffer[0] = (0x0F << 8) | 'H';
}
