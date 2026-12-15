#include "../drivers/vga_driver/vgaDriver.c"

void kernel_loop(){
	while(1){
		
		
	}
}

int kmain(){
	vgaClearAll();
	vga_main();
	return 0;
}
