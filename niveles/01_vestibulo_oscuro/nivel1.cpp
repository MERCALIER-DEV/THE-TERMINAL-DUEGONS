#include "nivel1.h"
#include "sit1_1.h"
#include "sit1_2.h"
#include "sit1_3.h"
#include "sit1_4.h"
#include "sit1_5.h"
#include <iostream>

bool jugar_nivel1(){
      return sit1_1() && sit1_2() && sit1_3() && sit1_4() && sit1_5();
      //return true;  
      
      /* Cambiar a true para probar el flujo del juego 
      sin jugar los niveles, si se requiere probar 
      todos los niveles comentar la linea 11 y descomentar la linea
      10 que activa todos los niveles 
      Nota: elimira la linea 11 al completar el juego para evitar algun 
      inconveniente mas adelante*/
}