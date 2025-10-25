#include <LiquidCrystal.h>

#define WIN_WIDTH 80
#define WIN_HEIGHT 16


const int rs=12, en=11, d4=5, d5=4, d6=3, d7=2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

byte NAME[8] ={
    0b01010,
    0b01010,
    0b01010,
    0b01010,
    0b01010,
    0b01010,
    0b01010,
    0b01010,
};

byte videoBuffer[256] = {0};

void DrawPixel(int x, int y) {
    if(x>=80 || y>=16) return;
    videoBuffer[y*16+(int)floor(x/5)] = 0b11111 & (0b10000 >> x%5);
    Serial.print("Drawing pixel at: "); Serial.print(y*16+(int)floor(x/5)); Serial.print(" ("); Serial.print(videoBuffer[y*16+(int)floor(x/5)]); Serial.println(")");
}

void PrintVideoBufferToSerial() {
    for(int i =0; i < sizeof(videoBuffer); i++) {
        if(i%16 == 0) {
            Serial.print("\n");
        }
        Serial.print(videoBuffer[i]);
        Serial.print("\t");
    }
}

void clearVideoBuffer() {
    for(int i=0; i<sizeof(videoBuffer); i++) {
        videoBuffer[i] = 0x00;
    }
}


//videoBuffer to the display
void VPush() {
    byte block[8] = {0};

    for(int i=0; i<16; i++) {
        for(int j1=0;j1<WIN_HEIGHT;j1+=8) {
            
            //clear the block
            for(int k=0;k<8;k++) {
                block[k] = 0x00;
            }

            // go down vertially down the video array in groups of 8 bytes 
            for(int j2=0;j2<8; j2++) {
                block[j2] = videoBuffer[i+j1*16+j2*16]; 
                //Serial.print(videoBuffer[i+j1*16+j2*16]); Serial.print("\t");
                //Serial.println(i+j1*16+j2*16);
            }
            
            
            //int blockID = i+j1*2;
            //
            lcd.createChar(0, block);
            Serial.print("Block Placement*:"); Serial.print(i+j1*2);Serial.print("\t\t"); 
            for(int l=0; l<8; l++) {
                Serial.print(block[l]);
            }
            Serial.print("\n\n");
            lcd.setCursor(i, j1/8);
            lcd.write((byte)0);
        }
        

    }

}


void setup() {
    delay(100);
    lcd.begin(16, 2);
    Serial.begin(9600);
    lcd.noAutoscroll();
    //lcd.createChar(0, NAME);
    lcd.setCursor(0, 0);
    //lcd.write((byte) 0);
    clearVideoBuffer();
    //PrintVideoBufferToSerial();
    DrawPixel(0,0);
    DrawPixel(5,0);
    DrawPixel(1,2);
    DrawPixel(12,3);
    DrawPixel(53,10);
    PrintVideoBufferToSerial();
    Serial.print("\n\n\n");
    VPush();




    /*
          ██████████          
      ████▒▒▒▒▒▒▒▒▒▒████      
    ██▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒██    
  ██▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒██  
  ██▒▒▒▒██▒▒▒▒▒▒▒▒▒▒██▒▒▒▒██  
██▒▒▒▒▒▒▒▒██▒▒▒▒▒▒██▒▒▒▒▒▒▒▒██
██▒▒▒▒▒▒▒▒▒▒██▒▒██▒▒▒▒▒▒▒▒▒▒██
██▒▒▒▒▒▒▒▒████▒▒████▒▒▒▒▒▒▒▒██
██▒▒▒▒▒▒▒▒████▒▒████▒▒▒▒▒▒▒▒██
██▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒██
  ██▒▒▒▒▒▒▒▒██████▒▒▒▒▒▒▒▒██  
  ██▒▒▒▒▒▒██▒▒▒▒▒▒██▒▒▒▒▒▒██  
    ██▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒██    
      ████▒▒▒▒▒▒▒▒▒▒████      
          ██████████          

*/
    lcd.setCursor(0,0);
    byte Fill[8] = {
        0b11111,
        0b11111,
        0b11111,
        0b11111,
        0b11111,
        0b11111,
        0b11111,
        0b11111
    };
    lcd.createChar(0, Fill);


}

void loop() {
}
