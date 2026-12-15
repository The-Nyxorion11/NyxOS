#include <stdint.h>

//conecta con el vga a su direccion de memoria

volatile uint16_t *vga_buffer = (volatile uint16_t *)0xB8000;

static uint16_t y = 0;
static uint16_t x = 0;

//pa comparar
uint8_t compare(char text1[], char text2[]){
	uint8_t i = 0;	
	while(text1[i] != '\0' && text2[i] != '\0'){
		if(text1[i] != text2[i]){
			return 0;
		}
		i++;
	}
	
	return (text1[i] == '\0' && text2[i] == '\0');

}

//salto de linea
void nextLine(){
	x = 0;
	if(y >= 25){
		y--;
	}else{
		y++;
	}
}


//calcula la pos del caracter
uint16_t pos(){
	x++;

	//renglones
	if(y >= 25){ 
		y--;
		x = 0;
	}else{
		if(x >= 80){
			y++;
			x = 0;

		}
	}

	return y * 80 + x;
}


//pa escribir un caracter
void vgaWrite(uint16_t pos, char letter){
	vga_buffer[pos] = (0x0F << 8) | letter; 
}

//ya imprime cadenas bien UMAZING
void print(char text[]){
	char n[] = "\n";
	
	if (compare(text, n)){
		nextLine();
		return;
		
	}
	for(unsigned int i = 0; text[i] != '\0'; i++){
		vgaWrite(pos(), text[i]);
	}
}

//pa limpiar todo bien UMAZING 
void vgaClearAll(){
	for(uint16_t i = 0; i <= 1999; i++){ vga_buffer[i] = (0x0F << 8) | ' '; }	
}



void vga_main(){
	vgaWrite(pos(), 'H');
	nextLine();
	print("Agnes Tachyon");
	print("\n");
	print("Sonna nikimi");
}
