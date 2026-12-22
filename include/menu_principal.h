#pragma once

#include "cabesera.h"
#include "cajas_dialogo.h"

auto crear_dialogo = [](const std::vector<std::string>& opciones,
                           int& seleccion,
                           const Elements& contenido,
                           std::function<void()> accion) {
       auto caja = std::make_shared<cajas_dialogo>();
       caja->textos = contenido;

       auto menu = caja->menu_sit(opciones, seleccion, std::move(accion));

       return Renderer(menu, [caja, menu]() {
           return vbox({
               cabesera_menu_principal,
               hbox({ menu->Render() | center | border, caja->texto_sit() }) | flex | border,
           });
       });
   };

enum class estado_menu{

    inicio,
    jugar,
    salir,

};

   inline bool menu_principal(){

    estado_menu estado_menu = estado_menu::inicio;

    if (estado_menu == estado_menu::inicio) {
       auto screen = ScreenInteractive::Fullscreen();
       std::vector<std::string> opcines = {
           "Jugar al juego",
           "Salir del juego",
       };
       int seleccion = 0;

       screen.Loop(crear_dialogo(opcines, seleccion, {
           paragraph("MENU PRINCIPAL"),
       }, [&] {
           if (seleccion == 0) {
               estado_menu = estado_menu::jugar;
           } else if (seleccion == 1) {
               estado_menu = estado_menu::salir;
           }
           screen.ExitLoopClosure()();
       }));
   }

   if(estado_menu == estado_menu::salir)return true;


   return false;
   }
