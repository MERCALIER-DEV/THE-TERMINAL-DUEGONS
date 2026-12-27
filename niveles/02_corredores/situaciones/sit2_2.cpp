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

enum class estadosit2_2{

    vivo,

    //estados base

    pasillo_1ro,
    pasillo_2do,
    pasillo_3ro,
    pasillo_4to,
    pasillo_5to,

    //ramificasiones de 1er pasillo

    pasillo1_puerta,
    pasillo1_pasillo,

    // ramificaciones de 2do pasillo

    pasillo2_puerta,
    pasillo2_explorar,

    //ramificaciones al explorar sala

    explo_frente,
    explo_ocultar,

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
   estadosit2_2 estado_actual = estadosit2_2::vivo;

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
           estado_actual = estadosit2_2::pasillo_1ro;
       } else if (seleccion == 1) {
           estado_actual = estadosit2_2::pasillo_2do;
       } else if (seleccion == 2) {
           estado_actual = estadosit2_2::pasillo_3ro;
       } else if (seleccion == 3) {
           estado_actual = estadosit2_2::pasillo_4to;
       } else if (seleccion == 4) {
           estado_actual = estadosit2_2::pasillo_5to;
       }
       screen.ExitLoopClosure()();
   }));

  /* ***************************************************************************************************************
  ******************************************************************************************************************
  ramificaciones de 1er pasillo ********************************************************************************* */

  if (estado_actual == estadosit2_2::pasillo_1ro) {
        std::vector<std::string> opcines = {
            "ir por la puerta",
            "ir por el pasillo",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("decides explorar el 1er pasillo en el encuentras una puerta y un pasillo, que vas a hacer?"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::pasillo1_puerta;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_2::pasillo1_pasillo;
            } 
            screen.ExitLoopClosure()();
        }));
    }

  /* ***********************************************************************************************************************
  ramificacones de muerte asl explrar el 1er pasillo ************************************************************************/

  //al ir por la puerta
    if (estado_actual == estadosit2_2::pasillo1_puerta){
     
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("tras abrir la puerta ves que en realidad habia un vertedero toxico y trampas de gas descompuestas, tales gases salen de alli asfixiandote y mueres."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }
  
    //al ir por el pasillo
    if (estado_actual == estadosit2_2::pasillo1_pasillo) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("decides recorrer el pasillo es corto al parecer, pero pisas una placa de precion que habre una placas en el piso y debajo habia lava, simplemente te dejas caer y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }
  /* ***************************************************************************************************************
  ******************************************************************************************************************
  ramificaciones de 2do pasillo ********************************************************************************* */

  if (estado_actual == estadosit2_2::pasillo_2do) {
        std::vector<std::string> opcines = {
            "ir hacia la puerta",
            "explorar la sala grande",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("decides adentrarte en el 2do pasillo alli encuantra una puerta y una sala grande que vas a hacer"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::pasillo2_puerta;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_2::pasillo2_explorar;
            } 
            screen.ExitLoopClosure()();
        }));
    }

  /* ********************************************************************************************************************
  ramificaciones de muerte de segundo pasillo ************************************************************************ */

  //al ir por la puerta
    if (estado_actual == estadosit2_2::pasillo2_puerta){
     
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("tras abrir la puerta, te adentras en un corto pasillo donde se ve otra puerta, pero escuchas unos pasos atras, un arco tensandose y el aire sinedo cortado, derrepente tienes un flecha clavada ves una figura negra en el fondo pero antes de que pudiera detallar mueres "),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }

  /* **************************************************************************************************************************
  ramificaciones al explorar la sala grande ******************************************************************************** */

  if (estado_actual == estadosit2_2::pasillo2_explorar) {
        std::vector<std::string> opcines = {
            "ir de frente al arquero",
            "ocultarte tras la pared",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("exploras la sala grande, pero te encuentra con un duende arquero con ganas de matarte, que vas a hacer?"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::explo_frente;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_2::explo_ocultar;
            } 
            screen.ExitLoopClosure()();
        }));
    }
  /* ****************************************************************************************************************************
  ramificaciones de muerte al explorar sala ************************************************************************************* */

  //al ir de frente
    if (estado_actual == estadosit2_2::explo_frente){
     
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te vas de frente con valentia al duende, pero el mismo dispara su arco antes de que te pudieras asercar y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }
  
    //al ocultarte
    if (estado_actual == estadosit2_2::explo_ocultar) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("rapidamente te ocultas detras de la pared, pero el duende avansa rapidamente hacia tu pocision y disapara su arco y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }

  /* *********************************************************************************************************************** 
  ***************************************************************************************************************************
  ramificaciones de 3ro pasillo********************************************************************************************** */

  if (estado_actual == estadosit2_2::pasillo_3ro) {
        std::vector<std::string> opcines = {
            "1",
            "2",
            "3",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("texto ramdom xd "),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::pasillo2_puerta;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_2::pasillo2_explorar;
            } else if (seleccion == 2) {
                estado_actual = estadosit2_2::pasillo2_explorar;
            } 
             
            screen.ExitLoopClosure()();
        }));
    }

  return false;  
}