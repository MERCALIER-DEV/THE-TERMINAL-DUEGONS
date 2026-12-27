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

    //ramificaciones al explorar primeramente sin tomar nada del guardia

    explor_puerta,
    explor_1erpasillo,
    explor_2dopasillo,

    //ramificaciones de explorar el sugundo pasillo

    pas2do_atk_mago, //deberia ser 2dopas_... pero el enum class se comporta raro si el primer caracter es un numero
    pas2do_def_mago,

    // ramificaciones de atacar mago

    atk_mag_estocada,
    atk_mag_corte,

    // ramificaciones al defenderte del mago

    def_mag_escudo,
    def_mag_retro,

    //ramificaciones al explorar el 1er pasillo

    pas1er_nota,
    pas1er_no_nota,
    pas1er_correr,

    //ramificaciones al explorar el primer pasillo

    pas1er_n_ir_puerta1,
    pas1er_n_ir_puerta2,
    pas1er_n_ir_pass,
    pas1er_n_ir_devol_pasillo,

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
            paragraph("decides no tomar nada y seguir tu camino en este sitio, pero justo antes de empezar a moverte aparece un mago de fuego por uno de los pasillo que parecia esperarte, el mismo te lanza una bola de fuego que te quema a ti y los restos del guardia, y mueres"),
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
    if (estado_actual == estadosit2_1::ir_explo_puerta){
     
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
    if (estado_actual == estadosit2_1::ir_explo_pasillo) {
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

    /* ******************************************************************************** 
    ******************************************************************************************
    ramificaciones de explorara sala ********************************************************/

    if (estado_actual == estadosit2_1::explorar) {
        std::vector<std::string> opcines = {
            "ir por la puerta",
            "ir por el 2do pasillo",
            "ir por 1er pasillo",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("decides no tomar nada del guardia y te encaminas a explorar a tu alrededor, encuentras varios caminos que puedes tomar, que vas a hacer?"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::explor_puerta;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_1::explor_2dopasillo;
            } else if (seleccion == 2) {
                estado_actual = estadosit2_1::explor_1erpasillo;
            } 
            screen.ExitLoopClosure()();
        }));
    }

    /* *************************************************************************************
    ramificaciones de muerte la explorar sala **********************************************/

     if (estado_actual == estadosit2_1::explor_puerta) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("decides explorar la puerta de una ves sin tomar nada del guardia, detras de puerta hay un largo pasillo que recorres, derrepente caes en una trampa de puas de la cual no puedes salir, en tu agonia en la trampa ven un ente flotando parece un fantasma pero muy oscuro que te dice: ESTARAS ATRAPADO POR SIEMPRE AQUI, NO VAS A PODER SALIR DE AQUI, NO IMPORTA LO QUE HAGAS. y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }

    /* ****************************************************************************************************************
    ramificaciones de al explorar 2dopasillo***************************************************************************************************** */

    if (estado_actual == estadosit2_1::explor_2dopasillo) {
        std::vector<std::string> opcines = {
            "atacar al mago esqueleto",
            "defenderte de cualquier cosa que haga",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("decides ir por el segundo pasillo de la sala en tu camino encuentras un mago de fuegos que se percata rapidamente de tu presencia, que vas hacer?"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::pas2do_atk_mago;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_1::pas2do_def_mago;
            } 
            screen.ExitLoopClosure()();
        }));
    }

    /* **************************************************************************************************
    ramificaciones la atacar el mago ***************************************************************** */

    if (estado_actual == estadosit2_1::pas2do_atk_mago) {
        std::vector<std::string> opcines = {
            "lanzar una estocada",
            "hacer un corte limpio",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("el mago ya esta preparando su bola de fuego de que forma lo vas a atacar."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::atk_mag_estocada;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_1::atk_mag_corte;
            } 
            screen.ExitLoopClosure()();
        }));
    }

    /* ************************************************************************************************************ 
    ramifcaciones de muerte al atacar al mago ********************************************************************/

    //al hacer corte
    if(estado_actual == estadosit2_1::atk_mag_corte) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("En lo que realizas un corte limpio el mago lo esquiva rapidamente y te lanza sin darte oportunidad a reaccionar su bola de fuego la cual te quema vivo y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }
    
    //al hacer corte
    if(estado_actual == estadosit2_1::atk_mag_estocada) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("En lo que realizas la estocada el mago lo esquiva rapidamente y te lanza sin darte oportunidad a reaccionar su bola de fuego la cual te quema vivo y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }

    /* ******************************************************************************************************************** 
    ramificaciones de defendete contra el mago ************************************************************************* */

    if (estado_actual == estadosit2_1::pas2do_def_mago) {
        std::vector<std::string> opcines = {
            "poner tu escudo en frente",
            "retroseder rapidamente",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("el mago ya esta preparando su bola de fuego de que forma te vas a defenderte."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::def_mag_escudo;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_1::def_mag_retro;
            } 
            screen.ExitLoopClosure()();
        }));
    }

    /* ************************************************************************************************************** 
    Ramificaciones de muerte al defenderte del mago ************************************************************** */

    
    //al usar escudo
    if(estado_actual == estadosit2_1::def_mag_escudo) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("pones tu escudo por delante firmemente el mago laza su bola de fuego y calsina tu escudo y a ti como si nada y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }
    
    //al retroceder
    if(estado_actual == estadosit2_1::def_mag_retro) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("das un gran salto hacia atras tomas gran distancia del mago pero igualmente te imapcata su bola de fuego y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }

    /* ****************************************************************************************** 
    ramificaciones de explorar 1er pasillo *********************************XD*************/
    
    if (estado_actual == estadosit2_1::explor_1erpasillo) {
        std::vector<std::string> opcines = {
            "tomar la nota",
            "no tomar la nota",
            "correr por instinto",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("Recorres el 1er pasillo en tu camino tu instinto persive peligro cerca un reto despues ve una hoja gabarateada en el piso, que vas hacer? "),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::pas1er_nota;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_1::pas1er_no_nota;
            } else if (seleccion == 2) {
                estado_actual = estadosit2_1::pas1er_correr;
            } 
            screen.ExitLoopClosure()();
        }));
    }

    /**********************************************************************************************************************
     ramificaciones de muerte al explorar el 1er pasillo************************************************************************************************************************************* */

      //al no tomar la nota
    if(estado_actual == estadosit2_1::pas1er_no_nota) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("decides ignorar la nota pero platon dijo que la ignorancia es el peor de los males y entonses justo despues de dar un paso pisas una trampa de puas camuflada y mueres.(y todo por tu ignorancia)"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }
    
    // al correr por instinto
    if(estado_actual == estadosit2_1::pas1er_correr) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("simplemente corres libre por el pasillo sin siquiera pensar en la nota huyendo de un pocible peligro, solo que ese peligro esta en una trampa de puas que no viste la pisas y mueres.(animalia de monte, como vas a correr por un sitio peligroso)"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }

    /************************************************************************************************************************************
    Ramificaciones al tomar la nota*/

    if (estado_actual == estadosit2_1::pas1er_nota) {
        std::vector<std::string> opcines = {
            "ir por la primera puerta",
            "ir por la segunda puerta",
            "ir por aquel pasillo",
            "devolverte por este pasillo",
        };
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("Tomas la nota del piso se ve que fue gabareateada rapidamente y es antigua por la condicion en la que esta el papel, esto es lo que logras leer de la nota:Entrada 2 de vitacaora de viaje: Explorando el antiguo edificio se dice que ha desaparecido mucha gente por eso el rey nos encomendo esta mision para... sin embargo este sitio es un autentico laberinto y esta lleno de peligro hay que ser precavidos, mucha gente dice que es solo un sitio maldito pero... y bueno a tener cuidado por estos lados, fin de entrada. por parte de: EQUIPO ESPECIAL DE EXPLORACION DEL REY. tras leer la nota de percatas de una trampa de puas en le piso y la evades y decides seguir con tu camino, ves que el pasillo es muy largo pero hay otra 2 puerta, un pasillo, que vas hacer"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::pas1er_n_ir_puerta1;
            } else if (seleccion == 1) {
                estado_actual = estadosit2_1::pas1er_n_ir_puerta2;
            } else if (seleccion == 2) {
                estado_actual = estadosit2_1::pas1er_n_ir_pass;
            } else if (seleccion == 3) {
                estado_actual = estadosit2_1::pas1er_n_ir_devol_pasillo;
            }
            screen.ExitLoopClosure()();
        }));
    }

    /* *********************************************************************************************
    ramificaciones de muerte al explorar el primer pasillo ***************************************** */

    
      //por la primera puerta
    if(estado_actual == estadosit2_1::pas1er_n_ir_puerta1) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("Cruzas la primera puerta y ves que era falsa por que habia ladrillo detras la puerta pero al darte la vuelta sale algo misteriso de esa 'falsa' que te apunala por la espalda a traves de una parte que no cubre tu armadura y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }
    
      //por la segunda puerta
    if(estado_actual == estadosit2_1::pas1er_n_ir_puerta2) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("abres la otra puerta y ves un vacio incomensurable como si detras de esa puerta no existiera adsulutamente nada, te quedas un rato viendo tal cosa pero, derrepente aparece algo por atras que te da una patada y te lanza a quel vacio y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }

    
      //por ir por el pasillo
    if(estado_actual == estadosit2_1::pas1er_n_ir_pass) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("atraviesas el otro pasillo, es un poco mas corto que el anterior en el solo hay unos cadaberes sin nada importante ni util, pero notas que los huesos de esos cadaveres estan desornados, lisos y algunos mordidos como si los lamieran y comieran, despues ves una gota de agua caer del techo miras ariiba y hay una critura extrania que abalansa sobre ti comiendote con su gran y malolienta boca y mueres"),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }
    
    // al devolverte del pasillo
    if(estado_actual == estadosit2_1::pas1er_n_ir_devol_pasillo) {
        std::vector<std::string> opcines = {"Salir"};
        int seleccion = 0;

        screen.Loop(crear_dialogo(opcines, seleccion, {
            paragraph("Te devuelves del pasillo largo pensado que no hay nada util alli o interesante, derrepente pisas una trampa de puas, mientras caes se te acuerdas de que eres olvidadiso y no recuerdas ver esta trampa y mueres."),
        }, [&] {
            if (seleccion == 0) {
                estado_actual = estadosit2_1::salir;
            }
            screen.ExitLoopClosure()();
        }));
        if (estado_actual == estadosit2_1::salir) return false;
    }

    //fin de la sit2_1

 return false;
}