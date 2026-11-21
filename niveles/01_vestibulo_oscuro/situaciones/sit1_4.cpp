#include <iostream>
#include <string>
#include <vector>
#include <ftxui/screen/screen.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include "sit1_4.h"
#include "cabesera.h"
#include "cajas_dialogo.h"

   enum class estadosit1_4{
      vivo,

      //estados base 

      no_tomar_anillo,

      //ramificaciones al no tomar el anillo

      frente_guardia,
      defenderse_guardia,
      esperar_guardia,
      def_cont_guardia,
      equilibrio_guardia,

      // ramificaciones de de frente guardia

      lan_estocada,
      lan_espada,

      //ramificaciones de defenderse del guardia

      seguir_defendiendo,
      intentar_escapar,


      salir,
   };

bool sit1_4(){

    /* ***********************************************************************************************************************************************************
    empiesa la sit1_3 ********************************************************************************************************************************************
    ************************************************************************************************************************************************************** */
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

    auto screen = ScreenInteractive::Fullscreen();
    estadosit1_4 estado_actual = estadosit1_4::vivo;

    /* ************************************************************************************************************************************
    ******************************************************************************************************************************************
    inicio de la sit1_4 */
    if (estado_actual == estadosit1_4::vivo) {
        std::vector<std::string> opcines = {
            "tomar el anillo",
            "continuar sin el anillo",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("atraviesas la puerta izquierda, en ella hay un largo pasillo encuentras el cuerpo de otro aventurero esta tan viejo que solo quedan lo huesos el cadaver tiene un anillo no sabes para que pueda servir tal objeto, que vas hacer?"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::vivo;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_4::no_tomar_anillo;
            }
            screen.ExitLoopClosure()();
        }));
    }

    if (estado_actual == estadosit1_4::vivo) return true;

    /* ************************************************************************************************************************************
    ramificaciones al no tomar el anillo***************************************************************************************************************************************** */

    if (estado_actual == estadosit1_4::no_tomar_anillo) {
        std::vector<std::string> opcines = {
            "irse de frente al guardia",
            "defenderte hasta que el guardia se canse",
            "esperar que se acerque un poco",
            "defenderte y contraatacar",
            "hacer un equilibrio entre ataque, defensa y contraataque",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("decides no tomar el anillo y continuar por el pasillo, despues de un rato encuentras una puerta que te lleva a una sala vigilada por un guardia el guardia te ve como una amenaza y se dirige hacia ti, que vas hacer?"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::frente_guardia;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_4::defenderse_guardia;
            } else if (seleccion == 2) {
                estado_actual = estadosit1_4::esperar_guardia;
            } else if (seleccion == 3) {
                estado_actual = estadosit1_4::def_cont_guardia;
            } else if (seleccion == 4) {
                estado_actual = estadosit1_4::equilibrio_guardia;
            }
            screen.ExitLoopClosure()();
        }));
    }

    /* *********************************************************************************************
    ramificaciones frente guardia ****************************************************************** */

    
    if (estado_actual == estadosit1_4::frente_guardia) {
        std::vector<std::string> opcines = {
            "realizar una estocada",
            "lanzar la espada como una lanza",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te lanzas de frente al guardia en tu camino debes elegir la tactica de ataque"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::lan_estocada;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_4::lan_espada;
            }
            screen.ExitLoopClosure()();
        }));
    }

    /* ******************************************************************************************************
    ramificaciones de muerte ********************************************************************************                                   XD */


    // al lanzar estocada
    if (estado_actual == estadosit1_4::lan_estocada) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("realizas la estocada pero el guardia esquiva tu ataque y te apunala con su lansa y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return 0;
    }

    //al lanzar la espada
    if (estado_actual == estadosit1_4::lan_espada) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("lanzas tu espada con todas tus fuerzas pero la espada impacta con la empunadura al guardia, el mismo se rie de semenjante estupides y te apunala con tu lanza y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return 0;
    }

    /* ***************************************************************************************************************************************************
    ramificaciones al defenderte del guardia*************************************************************************************************************************************************** */

    if (estado_actual == estadosit1_4::defenderse_guardia) {
        std::vector<std::string> opcines = {
            "seguir defendiendo hasta que el guardia se canse",
            "intentar escapar",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te defiendes del guardia haces imprecinantemente parry a todos sus ahora que vas hacer"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::seguir_defendiendo;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_4::intentar_escapar;
            }
            screen.ExitLoopClosure()();
        }));
    }

    /* *******************************************************************************************************************************************
    ramificaciones de muerte al defenderse del guardia*************************************************************************************************************************************************** */

    // al seguir defendiendo
    if (estado_actual == estadosit1_4::seguir_defendiendo) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te sigues defendiendo del guardia, pero no ves el guardia sudar una gota mientras tu ya estas exasuto, te desmayas del cansancio el guardia clava su lanza en tu espalda y mueres  "),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return 0;
    }

    //al lanzar la espada
    if (estado_actual == estadosit1_4::intentar_escapar) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("intentas escapar con la poca energia que te queda, pero la puerta donde entraste estaba cerrada y el guarda arroja con fuerza su lanza te impacta en el pecho y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return 0;
    }

    /* ****************************************************************************************************** 
    ramificacion al esperar que le guardia se acercara*/

    if (estado_actual == estadosit1_4::defenderse_guardia) {
        std::vector<std::string> opcines = {
            "",
            "",
            "",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te defiendes del guardia haces imprecinantemente parry a todos sus ahora que vas hacer"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::seguir_defendiendo;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_4::intentar_escapar;
            }
            screen.ExitLoopClosure()();
        }));
    }

    


   return false; 
}