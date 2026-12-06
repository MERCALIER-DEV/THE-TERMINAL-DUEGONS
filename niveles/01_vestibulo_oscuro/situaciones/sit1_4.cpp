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

    // ramificaciones al esperar que se hacer que el guardia

      atk_barrido,
      def_cont,
      escapar,

    // ramificaciones al defenderte y contraatacar

      def,
      cont,

    //ramificaciones de defenderte 

      atk_def,
      retr_def,

    //ramificaciones al contraatacar al guardia

      atk_herida,
      flanquear,

    //ramificaciones de mantener un equilibrio entre ataque, defensa y contraataque

      esperar_posicion,
      def_prox_ataque,
      cont_ataque,
      atk_directo,

    //ramificaciones al esperar en tu posicion
    
      atk_guardia,
      def_guardia,
      huir_guardia,

    //ramificaciones de defenderse de su proximo ataque

      def_escudo,
      tomar_distancia,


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
        if (estado_actual == estadosit1_4::salir) return false;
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
        if (estado_actual == estadosit1_4::salir) return false;
    }

    /* ***************************************************************************************************************************************************
    ramificaciones al defenderse del guardia*************************************************************************************************************************************************** */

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
        if (estado_actual == estadosit1_4::salir) return false;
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
        if (estado_actual == estadosit1_4::salir) return false;
    }

    /* ****************************************************************************************************** 
    ramificacion al esperar que le guardia se acercara *************************************************** */

    if (estado_actual == estadosit1_4::esperar_guardia) {
        std::vector<std::string> opcines = {
            "atacar con un barrido",
            "defenderte y contraatacar",
            "intentar escapar",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("esperaras que se acerque el guardia, estas muy alerta, el guardia ya esta bastante cerca, que vas hacer?"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::atk_barrido;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_4::def_cont;
            } else if (seleccion == 2) {
                estado_actual = estadosit1_4::escapar;
            }
            screen.ExitLoopClosure()();
        }));
    }

    /* **************************************************************************************************************
    ramificaciones de muerte **************************************************************************************** */

    // al seguir atacar
    if (estado_actual == estadosit1_4::atk_barrido) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("realizas un ataque de barrido, el guardia retrocede pero vuela para atcarte, con su lanza de apunala en el pecho y mueres."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return false;
    }

    //al defenderte y contraatacar
    if (estado_actual == estadosit1_4::def_cont) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("esperas su ataque logras deternerlo pero al intentar contraatacar dejas una apertura durante ataque que el guardia aprovecha para apunarlarte en el adomen y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return false;
    }

    // al escapar
    if (estado_actual == estadosit1_4::escapar) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("intentas escapar, pero al darte la vuelta el guardia arroja su lanza y te impacta en la cervical y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return false;
    }

    /* *******************************************************************************************************
    ramificaciones al defenderte contraatacar a el guardia */
    
    if (estado_actual == estadosit1_4::def_cont_guardia) {
        std::vector<std::string> opcines = {
            "defenderte de su proximo ataque",
            "contraatacar inmediatamente",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te pones en posicion defenciva ahora debes tomar una decision"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::def;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_4::cont;
            }
            screen.ExitLoopClosure()();
        }));
    }
    /* **********************************************************************************************************
    ramificaciones de defenderte ********************************************************************************/

    
    if (estado_actual == estadosit1_4::def) {
        std::vector<std::string> opcines = {
            "atacar",
            "retroseder",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("detienes su ataque con exito, ahora que vas hacer "),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::atk_def;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_4::retr_def;
            }
            screen.ExitLoopClosure()();
        }));
    }
    /* **********************************************************************************************************
     ramificaciones de muerte al defenderte *****************************************************************************/
     
    // atacar
    if (estado_actual == estadosit1_4::atk_def) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("realizas un ataque normal pero el guardia reliza un contraataque mortal y te apunala en el pecho y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return false;
    }

    //al retroseder
    if (estado_actual == estadosit1_4::retr_def) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("retrosedes de un salto pero no lo suficiente y el guardia aprovecha para apunalarte en el pecho y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return false;
    }

    /* **-**-**-**-*-**-**-**-**-**-**-**-**-**-**-**-**-**-**-**-**-**-**-**-**-**-*-**-**-**-**-**-*-**-**-**-**-*-**-*-**-
    ramificaciones al atacar *****************************************************************************/

    if (estado_actual == estadosit1_4::cont) {
        std::vector<std::string> opcines = {
            "atacar su herida",
            "flanquearlo y atacar su costado",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("atacas rapidamente el guardia resulta algo herido milagrosamente, entonses el guardia retrosede se pone en posicion defensiva, ahora que vas hacer"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::atk_herida;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_4::flanquear;
            }
            screen.ExitLoopClosure()();
        }));
    }
    /* **********************************************************************************************************************************
    ramificaciones de muerte al atacar****************************************************************************************************/
    
    // atacar herida
    if (estado_actual == estadosit1_4::atk_herida) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("atacas la herida del guardia pero contraatade forma devastadora apunalandote en el brazo derecho y el cuello y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return false;
    }

    //al flaquear
    if (estado_actual == estadosit1_4::flanquear) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("flanqueas al guardia lo tratas de atacar por el costado pero el recciona mas rapido que tu y te apunala en el pecho con su lanza y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return false;
    }

    /* ******************************************************************************************************************
    ramificaciones la mantener un equilibrio entre ataque, defensa y contraataque ************************************ */

    if (estado_actual == estadosit1_4::equilibrio_guardia) {
        std::vector<std::string> opcines = {
            "esperar en tu pocision",
            "defederte de su proximo ataque",
            "contraatacar inmediatamente",
            "atacar directamente",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te pones en posicion defensiva el guardia se acerca a ti, ahora que vas hacer"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::esperar_posicion;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_4::def_prox_ataque;
            } else if (seleccion == 2) {
                estado_actual = estadosit1_4::cont_ataque;
            } else if (seleccion == 3) {
                estado_actual = estadosit1_4::atk_directo;
            }
            screen.ExitLoopClosure()();
        }));
    }

    /* ********************************************************************************************************************
    ramificaciones al esperar en tu pocision****************************************************************************************************/

    if (estado_actual == estadosit1_4::esperar_posicion) {
        std::vector<std::string> opcines = {
            "atacar de frente",
            "defenderte de su proximo ataque",
            "huir de el",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("el guardia se a acercado a ti, ahora que vas hacer"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::atk_guardia;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_4::def_guardia;
            } else if (seleccion == 2) {
                estado_actual = estadosit1_4::huir_guardia;
            }
            screen.ExitLoopClosure()();
        }));
    }
    /* ********************************************************************************************************************
    ramificaciones de muerte al estar en posicion en tu pocision *************************************************/

    // atacar guardia
    if (estado_actual == estadosit1_4::atk_guardia) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("tratas de atacar al guardia pero el mismo se defiende y te apunala en el pecho y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return false;
    }

    //al defenderse guardia
    if (estado_actual == estadosit1_4::def_guardia) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("tratas de defenderte del guardia pero el mismo es mas rapido y te apunala en el pecho y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return false;
    }

    // al huir del guardia
    if (estado_actual == estadosit1_4::huir_guardia) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("vas a huir del guardia pero el mismo es mas rapido y te apunala en el pecho y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return false;
    }

    /* ******************************************************************************************************************
    ramificaciones de defenderse de su proximo ataque *************************************************/

    if (estado_actual == estadosit1_4::def_prox_ataque) {
        std::vector<std::string> opcines = {
            "usar tu escudo",
            "tomar distancia",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te pones muy alerta en tu pocision preparado para defenderte el guardia se acerca a ti, ahora que vas hacer"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::def_escudo;
            } else if (seleccion == 1) {
                estado_actual = estadosit1_4::tomar_distancia;
            } 
            screen.ExitLoopClosure()();
        }));
    }

    /* ************************************************************************************************************
    ramificaciones de muerte al defenderse de su proximo ataque *************************************************/

    
    // al usar tu escudo
    if (estado_actual == estadosit1_4::def_escudo) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("pones tu escudo para defenderte pero el guardia es tan fuerte que rompe tu escudo y te apunala en el pecho y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return false;
    }

    //al tomar distancia
    if (estado_actual == estadosit1_4::tomar_distancia) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("tomas distancia pero no fue la sufiente y el guardia te apunala en la cabesa y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return false;
    }

    /* **********************************************************************************************************************************
    ramificaciones al contraatacar inmediatamente************************************************************************************************************************************* */

     if (estado_actual == estadosit1_4::cont_ataque) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("realizas un contraataque exitoso contra el guardia pero el hiso en contraataque a tu contraataque y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return false;
    }

    /* *****************************************************************************************************
    ramificaciones de atacar directamente *****************************************************************/

     if (estado_actual == estadosit1_4::atk_directo) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("atacas de frente sin plan claro de ataque el guardia te ve como un blanco facil simplemente se mueve un poco su lanza y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit1_4::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit1_4::salir) return false;
    }




   return false; 
}