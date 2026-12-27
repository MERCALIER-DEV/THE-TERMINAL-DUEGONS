#include <iostream>
#include <string>
#include <vector>
#include <ftxui/screen/screen.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include "sit2_2.h"
#include "num_vercion.h"
#include "cajas_dialogo.h"
#include "cabesera.h"

using namespace ftxui;

enum class estadosit2_1{

    vivo,

    //estados base

    pasillo_1ro,
    pasillo_2do,
    pasillo_3ro,
    pasillo_4to,
    pasillo_5to,

    salir,

};

bool sit2_2(){

  auto crear_dialogo = [&](const std::vector<std::string>& opciones,
                           int& seleccion,
                           const Elements& contenido,
                           std::function<void()> accion) {
       auto caja = std::make_shared<cajas_dialogo>();
       caja->textos = contenido;

       auto menu = caja->menu_sit(opciones, seleccion, std::move(accion));

       return Renderer(menu, [caja, menu]() {
           return vbox({
               cabesera2,
               hbox({ menu->Render() | center | border, caja->texto_sit() }) | flex | border,
           });
       });
   };

   auto screen = ScreenInteractive::Fullscreen();
   estadosit2_1 estado_actual = estadosit2_1::vivo;

   std::vector<std::string> opcines = {
       "tomar el 1ro pasillo",
       "tomar el 2do pasillo",
       "tomar el 3ro pasillo",
       "tomar el 4to pasillo",
       "tomar el 5to pasillo",
   };
   int seleccion = 0;

   screen.Loop(crear_dialogo(opcines, seleccion, {
       paragraph("Recorres el primer pasillo algo largo, en el camino habia una trampa de avalancha que por suerte esquivas, despues de un rato por fin sales del pasillo llegas a una sala donde hay 5 PASILLLOS distintos una locura basicamente lo peor es que casi todos son iguales en aspecto, que vas hacer? "),
   }, [&] {
       if (seleccion == 0) {
           estado_actual = estadosit2_1::pasillo_1ro;
       } else if (seleccion == 1) {
           estado_actual = estadosit2_1::pasillo_2do;
       } else if (seleccion == 2) {
           estado_actual = estadosit2_1::pasillo_3ro;
       } else if (seleccion == 3) {
           estado_actual = estadosit2_1::pasillo_4to;
       } else if (seleccion == 4) {
           estado_actual = estadosit2_1::pasillo_5to;
       }
       screen.ExitLoopClosure()();
   }));


  return true;  
}