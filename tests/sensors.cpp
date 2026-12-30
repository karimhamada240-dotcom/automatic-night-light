#include <cassert>
#include <iostream>
#define A0 0
#define A1 1
#define OUTPUT 1
int pot=0,ldr=0,last=0;
void pinMode(int,int){}
void delay(int){}
void analogWrite(int p,int v){assert(p==9);assert(v>=0&&v<=255);last=v;}
int analogRead(int pin){return pin?pot:ldr;}
struct Sink{void begin(int){} template <typename T>void print(T){} template <typename T>void println(T){}} Serial;
void printState(const char*,int,int);
#include "../night_light/night_light.ino"
int main(){
 setup();
 for(pot=0;pot<=1023;pot++){
  ldr=1023;loop();assert(last==255&&isDark);
  ldr=0;loop();assert(last==254&&!isDark);
  for(int j=253;j>=0;j--){loop();assert(last==j);}
  loop();assert(last==0);
 }
 std::cout<<"Verified 1024 dial positions, darkness, light and fade\n";
}
