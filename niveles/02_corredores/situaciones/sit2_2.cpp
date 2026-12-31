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

    //Ramificaciones de 3er pasillo

    pasillo3_puerta1,
    pasillo3_puerta2,
    pasillo3_puerta3,

    // ramificaciones de pasillo 5

    pasillo5_acercarse,

    // ramificaciones de pasillo 4

    pasillo4_pass_izq,
    pasillo4_pass_der,
    pasillo4_puerta_cent,

    //ramificaciones de pasillo der

    pasillo_der_explo,
    pasillo_der_puerta,
    pasillo_der_pasillo,

    //ramificaciones de pasillo izq

    pasillo_izq_def,
    pasillo_izq_atk,
    pasillo_izq_huir,

    //Ramificaciones de puerta del centro

    puerta_levantar_vaso,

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
            "ir por la puerta izquierda",
            "ir por la puerta central",
            "ir por la puerta de la derecha",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("Vas por el 3er pasillo, y encuentras 3 puertas de madera no son muy elegantes, que vas a hacer? "),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::pasillo3_puerta1;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_2::pasillo3_puerta2;
            } else if (seleccion == 2) {
                estado_actual = estadosit2_2::pasillo3_puerta3;
            } 
             
            screen.ExitLoopClosure()();
        }));
    }

 /* ****************************************************************************************************************************
 Ramificaciones de muerte del pasillo3**************************************************************************************************************************** */

 //al ir por la puerta izquierda
    if (estado_actual == estadosit2_2::pasillo3_puerta1){    
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("atraviesas la puerta de la izquierda, la puerta cruje fuertemente, ves un poco de ojos flotando entre la oscoridad quedas horrorizado derrpenten ese mismos monstros de alli se te avalanzan repentinamente y mueres."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }
  
    //al ir por la puerta central
    if (estado_actual == estadosit2_2::pasillo3_puerta2) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("atravisas la puerta central, la puerta no suena, dentro parece que solo habia una pequena sala fria, exlporas un poco y no hay nada que resulte de interes o utilidad pero a lo que piensas salir la puerta se cierra sola repentinamente te hacercas a abrirla pero no abre, derrepente el aire se pone denso y mas frio que antes, llacen fantasmas en esta habitacion, le tiene un gran miedo a los fantasmas siempre pensaste que eran falsos, pero tenias tanto miedo que mueres a causa de ello."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }

    //al ir por la puerta derecha
    if (estado_actual == estadosit2_2::pasillo3_puerta3) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("atraviesas la puerta derecha, esta puerta suena muy fuerte al abrirse derrepente ves un fantasma flotando con una hoz y lo que parece ser su rostro es blanco, es la mismisima parca, se voltea, te ve de arriba abajo y dice: Otra alma para mi. sin que su hoz toque tu cuerpo mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }

    /* ***************************************************************************************************************
    ramificaciones de pasillo 5 *********************************************************************************** */

    if (estado_actual == estadosit2_2::pasillo_5to) {
        std::vector<std::string> opcines = {
            "Acercarse al origen del canto",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("Recorres el pasillo 5, ve que hay una puerta y la atraviesas, en el escuchas un dulse canto derrepente ves alucinaciones y tiene ganas de hacercarte al origen del canto, que vas hacer?"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::pasillo5_acercarse;
            } 
            screen.ExitLoopClosure()();
        }));
    }

    /* *********************************************************************************************************************************** 
    ramificaciones de muerte del pasillo 5 *************************************************************************************** */

    if (estado_actual == estadosit2_2::pasillo5_acercarse) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("Te acercas al origen del canto, ves que habia una sirena te parecio hermosa, pero cuando ya estas lo bastante cerca la misma te enviste y te come a pedasitos muriendo en el acto.")
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }

    /************************************************************************************************************************************
    ramificaciones de pasillo 4 ********************************************************************************************************************************* */

    if (estado_actual == estadosit2_2::pasillo_4to) {
        std::vector<std::string> opcines = {
            "recorrer el pasillo izq",
            "atravesar la puerta",
            "ir por el pasillo der",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("atravieasa el pasillo 4, alli por su puesto, hay mas puertas y pasillo que explorar, que vas hacer"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::pasillo4_pass_izq;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_2::pasillo4_puerta_cent;
            } else if (seleccion == 2) {
                estado_actual = estadosit2_2::pasillo4_pass_der;
            } 
             
            screen.ExitLoopClosure()();
        }));
    }
    /*************************************************************************************************************************
    ramificaciones de pasillo derecho *****************************************************************************************************************************/

    if (estado_actual == estadosit2_2::pasillo4_pass_der) {
        std::vector<std::string> opcines = {
            "atravesar la puerta",
            "explorar la sala",
            "ir por el pasillo",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("atraviesas el pasillo del pasillo 4 (eso no suena muy bien), alli te encuentra en una sala ni muy grande ni muy pequena con otras un pasillo y puerta pero al ver un poco la sala quisa alla mas cosas interesante, que vas hacer "),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::pasillo_der_puerta;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_2::pasillo_der_explo;
            } else if (seleccion == 2) {
                estado_actual = estadosit2_2::pasillo_der_pasillo;
            } 
             
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::pasillo_der_puerta) return true;
    }

    /*******************************************************************************************************************************
    ramificaciones de muerte de pasillo derecho********************************************************************************************************************************** */

    //al explorar
    if (estado_actual == estadosit2_2::pasillo_der_explo){    
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("te propones a explorar la sala con emocion, solo que al dar un paso en falso pisas una trampa electrica y de paso habia agua cerca y mueres."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }
  
    //al ir por pasillo
    if (estado_actual == estadosit2_2::pasillo_der_pasillo) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("atraviesas el pasillo lentamente pero emociando, pero derrepente oyes a tu espalda que un arco de tensa y depues tienes una flecha que atraviesa tu armadura y mueres "),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }

    /* ********************************************************************************************************************************
    ramificaciones de pasillo izquierdo ********************************************************************************************* */

    if (estado_actual == estadosit2_2::pasillo4_pass_izq) {
        std::vector<std::string> opcines = {
            "Defenderte de la criatura",
            "atacar al troll",
            "correr por tu vida",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("atraviesas el pasillo izquierdo, te lleva a una sala grande, pero en ella hay troll gigante mas o menos a tu vista dirias que esl doble o triple de tu altura, dudas vencerlo con tu anillo, que vas hacer"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::pasillo_izq_def;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_2::pasillo_izq_atk;
            } else if (seleccion == 2) {
                estado_actual = estadosit2_2::pasillo_izq_huir;
            } 
             
            screen.ExitLoopClosure()();
        }));
    }

    /******************************************************************************************************************************
    Ramificaciones de muerte pasillo izq  **********************************************************************************************************************/

    
    //al defenderte
    if (estado_actual == estadosit2_2::pasillo_izq_def){    
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("pones tu espada delante del troll pero si recuerdas que F = M * A a este bicho tiene masa de sobra pero al terminar el calculo ya te aplasto con tu bate y mueres."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }
  
    //al atacar
    if (estado_actual == estadosit2_2::pasillo_izq_atk) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("Tratas de atacar atacar al troll sientes la fuerza de tu anillo en tu brazo pero al atacar la espada solo hace un rasguno a la escala del troll a pesar de que fue una buena intencidad del golpe en el mismo troll de agarra como muneco y te arroja contra una pared y mueres")
            }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }

    //al huir
    if (estado_actual == estadosit2_2::pasillo_izq_huir) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("tratas de huir rapidamente pero el troll lanza su bate mientras corres y mueres")
            }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }

    /************************************************************************************************************************************ 
    ramificaciones de puerta centro *********************************************************************************************************************************/

    if (estado_actual == estadosit2_2::pasillo4_puerta_cent) {
        std::vector<std::string> opcines = {
            "levantar el vaso 1",
            "levantar el vaso 2",
        
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("atraviesas la puerta que esta entre los 2 pasillo, en ella encuentras un mago el cual te dice: Si juegas comigo puedes ganar una fortuna solo debes de adivinar en cual de los 2 vasos va esta piedra. tu aceptas el juego el mago coloca la piedra dentro del vaso claramente y mueve los vasos, que vas hacer?"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::puerta_levantar_vaso;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_2::puerta_levantar_vaso;
            }
             
            screen.ExitLoopClosure()();
        }));
    }

    /************************************************************************************************************************************ 
    Ramificaciones de muerte de puerta centro *********************************************************************************************************************************/

    //al huir
    if (estado_actual == estadosit2_2::puerta_levantar_vaso) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("Levantas el vaso escogido y ves que no habia nada alli, el mago dice en vos muy oscura: que mala suerte. Y te lanza un hechiso y mueres.")
            }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_2::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_2::salir) return false;
    }
    


  return false;  
}