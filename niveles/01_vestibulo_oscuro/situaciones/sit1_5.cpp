#include <iostream>
#include <string>
#include <vector>
#include <ftxui/screen/screen.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include "sit1_5.h"
#include "cabesera.h"
#include "cajas_dialogo.h"

enum class estadosit1_5{

   vivo,

   //estados base 

   atk_guardia,
   huid_guardia,

   // ramificaciones al atacar al guardia


      


   salir,







};

bool sit1_5(){

    auto crear_dialogo = [&](const std::vector<std::string>& opciones,
                            int& seleccion,
                            const Elements& contenido,
                            std::function<void()> accion) {
        auto caja = std::make_shared<cajas_dialogo>();
        caja->textos = contenido;
        auto menu = caja->menu_sit(opciones, seleccion, std::move(accion));

        return Renderer(menu, [caja, menu]() {
            return vbox({
                cabesera1,
                hbox({ menu->Render() | center | border, caja->texto_sit() }) | flex | border,
            });
        });
    };

    /* **********************************************************************************************
    *************************************************************************************************
    empiesa la sit1_5 *******************************************************************************/

      auto screen = ScreenInteractive::Fullscreen();
      estadosit1_5 estado_actual = estadosit1_5::vivo;

    if (estado_actual == estadosit1_5::vivo) {
        std::vector<std::string> opcines = {
            "atacar al guardia",
            "huir del guardia",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("tomas el extraño anillo lo pones en tu dedo indice y no pasa adsulatamente nada, piensas que solo es un adorno lo dejas por que se ve bien y continuas por el pasillo, despues de un rato encuentras una puerta que te lleva a una sala vigilada por un guardia, el mismo nota tu anillo y adocta una pocion defensiva como si supiera algo del anillo, que vas hacer?"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_5::atk_guardia;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_5::huid_guardia;
            }
            screen.ExitLoopClosure()();
        }));
    }

    /* ******************************************************************************************************
    ramificaciones al atacar al guardia ***************************************************************************************************************/

    

   return true; 
}