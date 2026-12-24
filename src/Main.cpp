#include "nivel1.h"
#include "nivel2.h"
#include "nivel3.h"
#include "nivel4.h"
#include "nivel5.h"
#include "menu_victoria.h"
#include "menu_principal.h"
#include "menu_GameOver.h"
#include "modo_prueba.h"
#include <iostream>
#include <string>
#include <vector>
#include <ftxui/screen/screen.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>

int main(){
   
    bool juego_activo = true;
    bool  modo_prueba_activo = true;

    while (juego_activo){

        while (modo_prueba_activo)
        {
         if(modo_prueba())return 0;
        }
        
        menu:
        if(menu_principal())return 0;
        volver:
        
        if(jugar_nivel1()){
           menu_victoria_1();

        }else{

        if(menu_GameOver()) goto menu;
        else goto volver;
        }
    

        if(jugar_nivel2()){

        }else{
        
        if(menu_GameOver()) goto menu;
        else goto volver;
        } 

        if(jugar_nivel3())
        {

        }else{

        if(menu_GameOver()) goto menu;
        else goto volver;
        }

        if(jugar_nivel4())
        {
        
        
        }else{

        if(menu_GameOver()) goto menu;
        else goto volver;    
        }

        if(jugar_nivel5())
        {

        }else{

        if(menu_GameOver()) goto menu;
        else goto volver;
        }

    }
    return 0;
}

