#pragma once

#include "cabesera.h"
#include "cajas_dialogo.h"

auto crear_dialogo_g = [](const std::vector<std::string>& opciones,
                           int& seleccion,
                           const Elements& contenido,
                           std::function<void()> accion) {
       auto caja = std::make_shared<cajas_dialogo>();
       caja->textos = contenido;

       auto menu = caja->menu_sit(opciones, seleccion, std::move(accion));

       return Renderer(menu, [caja, menu]() {
           return vbox({
               cabesera_menu_GameOver,
               hbox({ menu->Render() | center | border, caja->texto_sit() }) | flex | border,
           });
       });
   };

enum class estado_menu_g{

    inicio,
    menu_p,
    reiniciar,
    salir

};

   inline int menu_GameOver(){

    estado_menu_g estado_menuG = estado_menu_g::inicio;

    if (estado_menuG == estado_menu_g::inicio) {
       auto screen = ScreenInteractive::Fullscreen();
       std::vector<std::string> opcines = {
           "Ir al menu principal",
           "Volver a intertar desde el nivel 1",
          
       };
       int seleccion = 0;

       screen.Loop(crear_dialogo(opcines, seleccion, {
           paragraph("Has muerto por alguno de los males de mazmorra pero tienes algo que hacer y muy importante"),
       }, [&] {
           if (seleccion == 0) {
               estado_menuG = estado_menu_g::menu_p;
           } else if (seleccion == 1) {
               estado_menuG = estado_menu_g::reiniciar;
           } 
           screen.ExitLoopClosure()();
       }));
   }

   if (estado_menuG == estado_menu_g::menu_p) {
               return 1;
           } else if (estado_menuG == estado_menu_g::reiniciar) {
               return 2;
           } 

   
    return -1;
}
