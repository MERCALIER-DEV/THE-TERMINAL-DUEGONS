#pragma once

#include "cabesera.h"
#include "cajas_dialogo.h"
#include "nivel1.h"
#include "nivel2.h"
#include "nivel3.h"
#include "nivel4.h"
#include "nivel5.h"

auto crear_dialogo_pu = [](const std::vector<std::string>& opciones,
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

enum class modo_prueba_nivel{

    inicio,
    jugar1,
    jugar2,
    jugar3,
    jugar4,
    jugar5,
    salir,

};

   inline bool modo_prueba(){

    modo_prueba_nivel nivel_probar = modo_prueba_nivel::inicio;

   
       auto screen = ScreenInteractive::Fullscreen();
       std::vector<std::string> opcines = {
           "jugar nivel 1",
           "jugar nivel 2",
           "jugar nivel 3",
           "jugar nivel 4",
           "jugar nivel 5",
           "salir"
           
       };
       int seleccion = 0;

       screen.Loop(crear_dialogo_pu(opcines, seleccion, {
           paragraph("MODO PRUEBA: eliga el nivel a probar"),
       }, [&] {
           if (seleccion == 0) {
               nivel_probar =  modo_prueba_nivel::jugar1;
           } else if (seleccion == 1) {
               nivel_probar =  modo_prueba_nivel::jugar2;
           } else if (seleccion == 2) {
               nivel_probar =  modo_prueba_nivel::jugar3;
           } else if (seleccion == 3) {
               nivel_probar =  modo_prueba_nivel::jugar4;
           } else if (seleccion == 4) {
               nivel_probar =  modo_prueba_nivel::jugar5;
           } else if (seleccion == 5) {
               nivel_probar =  modo_prueba_nivel::salir;
           }
           screen.ExitLoopClosure()();
       }));
   

   switch (nivel_probar){

    case  modo_prueba_nivel::jugar1:
    jugar_nivel1();
    break;

    case  modo_prueba_nivel::jugar2:
    jugar_nivel2();
    break;

    case  modo_prueba_nivel::jugar3:
    jugar_nivel3();
    break;

    case  modo_prueba_nivel::jugar4:
    jugar_nivel4();
    break;

    case  modo_prueba_nivel::jugar5:
    jugar_nivel5();
    break;

    case  modo_prueba_nivel::salir:
    return true;
    break;

    default:

    break;
   }

   return false;
   }
