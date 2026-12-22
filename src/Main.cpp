#include "nivel1.h"
#include "nivel2.h"
#include "nivel3.h"
#include "nivel4.h"
#include "nivel5.h"
#include "menu_victoria.h"
#include "menu_principal.h"
#include "menu_GameOver.h"
#include <iostream>
#include <string>
#include <vector>
#include <ftxui/screen/screen.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>

int main(){
   
    bool juego_activo = true;

    while (juego_activo){
        menu:
        if(menu_principal())return 0;
        
        volver:
        int seleccion_g = 0;
        
        if(jugar_nivel1())
        {
           //menu_victoria_1();
           
           /*
           Nota: menu victoria esta comentado solo para testeo de rapido del desarrollo
           decomentar para incluirlo en el flujo del juego
           */
        }else
        {
           seleccion_g = menu_GameOver();
            if(seleccion_g == 1) goto menu;
            if(seleccion_g == 2) goto volver;
     
        }
    

        if(jugar_nivel2())
        {

        }else
        {
           seleccion_g = menu_GameOver();
            if(seleccion_g == 1) goto menu;
            if(seleccion_g == 2) goto volver;
        
        }
    }
/*
        if(jugar_nivel3())
        {

        }else
        {
            return 0;
        }

        if(jugar_nivel4())
        {

        }else
        {
            return 0;
        }

        if(jugar_nivel5())
        {

        }else
        {
            return 0;
        }

    */

    /* el resto de bucle while esta comentado 
    debido a que solo se esta probando el primer
    nivel y empesando el segundo se hira descomentando
    a medida que se avanza en el desarrollo */
    
    return 0;
}

