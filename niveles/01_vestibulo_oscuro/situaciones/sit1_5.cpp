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

   def_guardia,
   contr_guardia,

   // ramificaciones de defenderse del guardia

   atk_def_guardia,
   def_def_guardia,
   contr_def_guardia,

   // ramificaciones al huir del guardia

   puerta_huid,
   llorar_huid,
   valor_huid,
      
   // ramificaciones de muerte de valor_huid

   atk_valor_huid,
   def_valor_huid,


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

    if (estado_actual == estadosit1_5::atk_guardia) {
        std::vector<std::string> opcines = {
            "defenderte del guardia",
            "realizar un contraataque",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("atacas al guardia y el se defiende de forma exelente pero notas que le costo algo de esfuerzo, el preciso instante al atacarlo sientes una fuerza que te que no sabias que tenias, el guardia te dirije para ataque, que vas hacer?") 
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_5::def_guardia;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_5::contr_guardia;
            }
            screen.ExitLoopClosure()();
        }));
    }

    /* ******************************************************************************************************
    ramificaciones de muerte realizar contraataque ***************************************************************************************************************/

    if (estado_actual == estadosit1_5::contr_guardia) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("realizar un contraataque pero el gurdia el guardia se defiende rapidamente y te ataca demaciado rapido y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_5::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_5::salir) return false;
    }

      /* ******************************************************************************************************
      ramificaciones al defenderse del guardia ***************************************************************************************************************/

      if (estado_actual == estadosit1_5::def_guardia) {
        std::vector<std::string> opcines = {
            "atacar al guardia",
            "defenderse del guardia",
            "realizar un contraataque",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te defiendes del guardia el mismo retrocede un poco, el mismo instante no sentisre la fuerza del guardia en tu brazo y el anillo empieza a brillar, el guardia se prepara para atacarte, que vas hacer?") 
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_5::atk_def_guardia;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_5::def_def_guardia;
            } else if (seleccion == 2) {
                estado_actual = estadosit1_5::contr_def_guardia;
            }
            screen.ExitLoopClosure()();
        }));
        
    }

    /* ***************************************************************************************************************
    ramificacion pre-victoria ***************************************************************************************** */

    
      if (estado_actual == estadosit1_5::contr_def_guardia) {
        std::vector<std::string> opcines = {
            "descansar",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("realizas un contraataque exitoso contra el guardia y lo derrotas a pesar de que se defendio de tu contraataque murio igualmente, el mismo con su ultimo aliento dice: Gracias... por... liberarme... salvanos a todos... y el guardia muere, el anillo deja de brillar y se apaga ves que sale humo negro del guardia justo despues tu brazo se entumese fuertemente, que vas hacer?") 
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_5::vivo;
            } 
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_5::vivo) return true;
      }

    /* ******************************************************************************************************
    ramificaciones de muerte de def guardia ***************************************************************************************************************/

    // al atacar
    if (estado_actual == estadosit1_5::atk_def_guardia) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("realizas un ataque al guardia pero el mismo se realiza un contraataque muy rapido y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_5::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_5::salir) return false;
    }

    // al defenderse
    if (estado_actual == estadosit1_5::def_def_guardia) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te defiendes del guardia, en el mismo instante el anillo empieza a brillar hasta explotar con una fuerza descumunal y ambos salen volando, y quedan estampados en la pared muriendo los 2 en el acto."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_5::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_5::salir) return false;
    }

    /* ***************************************************************************************************************** 
    ramificaciones al huir del guardia ***************************************************************************************************************/

     if (estado_actual == estadosit1_5::huid_guardia) {
        std::vector<std::string> opcines = {
            "retroceder y abrir la puerta a patadas",
            "ponerse a llorar y rendirse",
            "tomar valor y atacar al guardia",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("vas a huir del guardia pero, que vas hacer?") 
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_5::puerta_huid;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_5::llorar_huid;
            } else if (seleccion == 2) {
                estado_actual = estadosit1_5::valor_huid;
            }
            screen.ExitLoopClosure()();
        }));
    }

    /* ***************************************************************************************************************** 
    ramificaciones de muerte al huir del guardia ***************************************************************************************************************/

      // al abrir la puerta a patadas
      if (estado_actual == estadosit1_5::puerta_huid) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("corres como gallina en matadero hacia la puerta al patearla te desgarras un tendon y el guardia aprovecha esa oportunidad para apuñalarte por la espalda y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_5::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_5::salir) return false;
    }

      // al ponerse a llorar y rendirse
      if (estado_actual == estadosit1_5::llorar_huid) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te pones a llorar y el guardia te apuñala por la espalda y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_5::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_5::salir) return false;
    }

    /* *****************************************************************************************************************
    ramificaciones al tomar valor y atacar al guardia ***************************************************************************************************************/

    if (estado_actual == estadosit1_5::valor_huid) {
        std::vector<std::string> opcines = {
            "atacar con nervios de acero",
            "defenderse del guardia",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("tomas valor para atacar al guardia, el mismo se prepara aun mas para atacarte, que vas hacer?") 
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_5::atk_valor_huid;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_5::def_valor_huid;
            }
            screen.ExitLoopClosure()();
        }));
    }

      /* *****************************************************************************************************************
      ramificaciones de muerte al tomar valor ***************************************************************************************************************/

       // al atacar
      if (estado_actual == estadosit1_5::atk_valor_huid) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te vas de frente al guardia a atcarlo pero inesperadamente tropiesas con una baldosa que sobresalia del suelo cayendo al piso y partiendote un diente, el guardia aprovecha la oportunidad para apuñalarte por la espalda y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_5::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_5::salir) return false;
    }

      // al defenderse
      if (estado_actual == estadosit1_5::def_valor_huid) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te pones en pocion defensiva y el guardia te ataca con una fuerza descomunal y mueres"),

        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_5::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_5::salir) return false;
    }

   return false; 
}