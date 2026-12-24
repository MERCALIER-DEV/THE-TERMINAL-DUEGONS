#include <iostream>
#include <string>
#include <vector>
#include <ftxui/screen/screen.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include "sit5_1.h"
#include "num_vercion.h"
#include "cajas_dialogo.h"
#include "cabesera.h"

using namespace ftxui;

enum class estadosit5_1{
   vivo,


   salir,
};

bool sit5_1(){

   auto crear_dialogo = [&](const std::vector<std::string>& opciones,
                           int& seleccion,
                           const Elements& contenido,
                           std::function<void()> accion) {
       auto caja = std::make_shared<cajas_dialogo>();
       caja->textos = contenido;

       auto menu = caja->menu_sit(opciones, seleccion, std::move(accion));

       return Renderer(menu, [caja, menu]() {
           return vbox({
               cabesera5,
               hbox({ menu->Render() | center | border, caja->texto_sit() }) | flex | border,
           });
       });
   };
 
   /* */
   auto screen = ScreenInteractive::Fullscreen();
   estadosit5_1 estado_actual = estadosit5_1::vivo;

    
        std::vector<std::string> opcines = {
            "continuar",
            "salir",
           
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("Nivel 5 todavia en desarrollo no jugable"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit5_1::vivo;
            } else if (seleccion == 1) {
                estado_actual = estadosit5_1::salir;
       }
            screen.ExitLoopClosure()();
        }));
    if(estado_actual == estadosit5_1::vivo) return true;
    if(estado_actual == estadosit5_1::salir) return false;

   return false;
}

