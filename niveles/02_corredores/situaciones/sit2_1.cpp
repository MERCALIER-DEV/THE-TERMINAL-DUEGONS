#include <iostream>
#include <string>
#include <vector>
#include <ftxui/screen/screen.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include "sit2_1.h"
#include "num_vercion.h"
#include "cajas_dialogo.h"
#include "cabesera.h"

using namespace ftxui;

enum class estadosit2_1{
    vivo,

    //estados base

    insp_guardia,
    explorar,

    //ramificaciones al inpeccionar el guardia

    tomar_armadura,
    tomar_alavarda,
    tomar_nada,

    //ramificaciones al tomar armadura del guardia

    ir_puerta,
    ir_2dopasillo,
    ir_tomar_alavarda,

    //ramificaciones al tomar la alvarda de primero

    alvar_explorar,
    alvar_1erpasillo,

    //ramificaciones al explorar sala despues de tomar alavadar

    ir_explo_puerta,
    ir_explo_pasillo,



    salir,
};

bool sit2_1(){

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
       "Inspeccionar los restos",
       "Continuar explorando",
   };
   int seleccion = 0;

   screen.Loop(crear_dialogo(opcines, seleccion, {
       paragraph("despues de tu descanso breve, te levantas con mas fuerza y determinacion, ves que el los restos del guardia caido, quisas puedas sacar algun objeto que todavia funcione, que vas hacer?"),
   }, [&] {
       if (seleccion == 0) {
           estado_actual = estadosit2_1::insp_guardia;
       } else if (seleccion == 1) {
           estado_actual = estadosit2_1::explorar;
       }
       screen.ExitLoopClosure()();
   }));

   /* ********************************************************************************************************************************
   ramificaciones al inpeccionar el guardia ************************************************************************************* */

   if (estado_actual == estadosit2_1::insp_guardia) {
        std::vector<std::string> opcines = {
            "tomar su armadura",
            "tomar su alavarda",
            "irte sin tomar nada",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te acercas al guardia caido, ves que tiene su alavarda y su armadura la cual no esta en muy buen estado despues de esa batalla, que vas hacer?"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::tomar_armadura;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_1::tomar_alavarda;
            } else if (seleccion == 2) {
                estado_actual = estadosit2_1::tomar_nada;
            }
            screen.ExitLoopClosure()();
        }));
    }

    /* *****************************************************************************************************************
    ramificaciones de muerte al inspeccionar el guardia ************************************************************* */

    //al tomar nada
    if (estado_actual == estadosit2_1::tomar_nada) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("tomas la alavarda del guardia, un arma un poco pesada para tu gusto, decides ir por 2do pasillo, te encuentras con un mago de fuego a una distancia que no te permite atacar, el mago prepara y lanza una bola de fuego rapidamente, te quema vivo esa bola de fuego y mueres."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }
  
    /* ******************************************************************************************************************
    ramificaciones al tomar armadura ************************************************************************************ */

    if (estado_actual == estadosit2_1::tomar_armadura) {
        std::vector<std::string> opcines = {
            "ir por la puerta",
            "recojer la alavarda del guardia",
            "ir por 1er pasillo",
            "ir por 2do pasillo",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("decides tomar su armadura, la equipas lentamente ya ponerse estos equipos es tardado, si bien no esta en su mejor estado es mejor que ir con tus ropajes de cuero de ciervo, ahora que estas mas relajado exploras mas la sala encuentras un 2 pasillos y una puerta, que vas hacer?  "),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::ir_puerta;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_1::ir_tomar_alavarda;
            } else if (seleccion == 2) {
                estado_actual = estadosit2_1::vivo;
            } else if (seleccion == 3) {
                estado_actual = estadosit2_1::ir_2dopasillo;
            }
            screen.ExitLoopClosure()();
        }));
        if(estado_actual == estadosit2_1::vivo) return true;
    }

    /* ***********************************************************************************************************
    ramificaciones de muerte al tomar armadura **************************************************************** */
 
    // al ir a la puerta
    if (estado_actual == estadosit2_1::ir_puerta) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("cruzas la puerta te lleva a un pasillo el cual es largo, despues de un rato caes en una trampa de puas bien camuflada y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }

    //al tomar alavarda 
    if (estado_actual == estadosit2_1::ir_tomar_alavarda) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("tomas la alavarda del guardia, un arma un poco pesada para tu gusto, decides ir por 2do pasillo, te encuentras con un mago de fuego a una distancia que no te permite atacar, el mago prepara y lanza una bola de fuego rapidamente, te quema vivo esa bola de fuego y mueres."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }
  
    //al ir a el 2do pasillo
    if (estado_actual == estadosit2_1::ir_2dopasillo) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("decides ir de una ves por el segundo pasillo, el mismo es un poco largo, al rato te encuentras con un mago de fuego a una distancia lejana cpomo para atacarle el mismo te ataca con una bola de fuego que te quema vivo y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }

    /* ***********************************************************************************************************
    ramifcaciones al tomar la alvarda de primero ******************************************************************************/

    if (estado_actual == estadosit2_1::tomar_alavarda) {
        std::vector<std::string> opcines = {
            "explorar sala",
            "ir por el 1er pasillo que viste ",
            
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("tomas su alavarda rapidamente, es un arma un poco pesada pero se equipa facilmente ahora decide que vas a hacer?"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::alvar_explorar;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_1::alvar_1erpasillo;
            } 
            screen.ExitLoopClosure()();
        }));
    }

    /* *************************************************************************************************************************
    ramificaciones de muerte de tomar alvadarda *******************************************************************************/
 
    // al ir por el 1er pasillo visto
    if (estado_actual == estadosit2_1::alvar_1erpasillo) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("recorres rapidamente el primer pasillo que ves pero derrepente te encuemtras con un mago de fuego que te dispara una bola de fuego y mueres."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }

    /* **********************************************************************************************************************
    ramificaciones depues de tomar alavarda ************************************************************************************************/

    if (estado_actual == estadosit2_1::alvar_explorar) {
        std::vector<std::string> opcines = {
            "ir por la puerta",
            "ir por el otro pasillo nuevo",
            
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("decides explorar mas la sala ademas del pasillo que viste encuentras otro pasillo y una puerta, que vas hacer?"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::ir_explo_puerta;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_1::ir_explo_pasillo;
            } 
            screen.ExitLoopClosure()();
        }));
    }

    /* *****************************************************************************************************
    ramificaciones de muerte de explorar sala *********************************************************** */

    //al ir por la puerta
    if (estado_actual == estadosit2_1::ir_tomar_alavarda) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("vas por la puerta descubierta en tu exploracion, lleva a un pasillo largo depues de recorrerlo un rato caes en una trampa de puas de cual no puedes salir y mueres."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }
  
    //al ir por el segunodo pasillo
    if (estado_actual == estadosit2_1::ir_2dopasillo) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("decides recorrer el segundo pasillo que viste ignorando el primer pasillo que viste este es algo largo pero aunque ves una trampa la pisas igualemte, no te dio tiempo de deternerte, la misma ocaciona uan avalancha de rocas y mueres."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }

    


 return false;
}