/**
 * @file PFinal1.cpp
 * @brief Programa principal per al control d'habitants de Girona.
 *
 * Aquest programa permet gestionar dades d'habitants, proporcionant opcions
 * per a l'anàlisi com el nivell d'estudis, moviments per districtes, edats, i més.
 */

#include <iomanip>
#include <iostream>
#include "Padro.h"
using namespace std;

void mostrarMenu() {
    cout << "********************************************\n";
    cout << "*              MENÚ PRINCIPAL              *\n";
    cout << "********************************************\n";
    cout << "01: Llegir dades\n";
    cout << "02: Existeix any\n";
    cout << "03: Obtenir nombre d'habitants\n";
    cout << "04: Obtenir nombre d'habitants d'un any\n";
    cout << "05: Obtenir nombre d'habitants d'un any i districte\n";
    cout << "06: Resum per estudis\n";
    cout << "07: Nombre d'estudis per districte\n";
    cout << "08: Resum nivell d'estudis\n";
    cout << "09: Resum de nacionalitats\n";
    cout << "10: Moviments d'una comunitat\n";
    cout << "11: Resum d'edats\n";
    cout << "12: Moviments dels vells\n";
    cout << "13: Més joves\n";
    cout << "14: Estudis any, districte, edat i nació\n";
    cout << "00: Sortir\n";
    cout << "********************************************\n";
    cout << "Selecciona una opció: ";
}

/**
 * @brief Punt d'entrada principal del programa.
 *
 * Aquest programa interactua amb l'usuari per a realitzar diverses
 * operacions relacionades amb el control de dades d'habitants.
 *
 * @return int Codi de sortida del programa (0 si és exitós).
 */
int main()
{
    Padro padro;
    int opcio = -1;

    while (opcio != 0) {
        cin >> opcio;

        switch (opcio) {
        case 1: {
            /**
             * @brief Llegeix les dades des d'un fitxer proporcionat per l'usuari.
             *
             * Sol·licita a l'usuari el camí del fitxer i processa les dades.
             */
            cout << "********************\n";
            cout << "* 01: Llegir dades *\n";
            cout << "********************\n";
            string path;
            cout << "Introdueix el camí del fitxer: ";
            cin >> path;
            int numLinies = padro.llegirDades(path);
            if (numLinies > 0) {
                cout << "Numero de linies: " << numLinies << endl;
            }
            else {
                cout << "Error al llegir les dades." << endl;
            }
            break;
        }
        case 2: {
            /**
             * @brief Comprova si un any existeix en les dades.
             *
             * Aquesta opció permet a l'usuari introduir un any i comprovar
             * si hi ha informació registrada per a aquest any al padró.
             */
            cout << "********************\n";
            cout << "* 02: Existeix any *\n";
            cout << "********************\n";
            int any;
            cout << "Any: ";
            cin >> any;
            if (padro.existeixAny(any)) {
                cout << "Any existent\n";
            }
            else {
                cout << "Any inexistent\n";
            }
            break;
        }
        case 3: {
            /**
         * @brief Obté el nombre total d'habitants per cada any registrat.
         *
         * Aquesta opció mostra un resum del nombre d'habitants per any
         * i calcula el valor mitjà dels habitants.
         */
            cout << "**********************************\n";
            cout << "* 03: Obtenir nombre d'habitants *\n";
            cout << "**********************************\n";

            auto habitants = padro.obtenirNumHabitantsPerAny(); // Obtener datos

            long totalHabitants = 0;
            for (const auto& pair : habitants) {
                int any = pair.first;
                long num = pair.second;

                // Imprimir resultados en el caso, no en el método
                cout << any << "   habitants:     " << num << endl;
                totalHabitants += num;
            }

            if (!habitants.empty()) {
                double promig = static_cast<double>(totalHabitants) / habitants.size();
                cout << "PROMIG : " << fixed << setprecision(2) << promig << endl;
            }

            break;
        }

        case 4: {
            /**
            * @brief Obté el nombre d'habitants per districte en un any determinat.
            *
            * Aquesta opció permet a l'usuari introduir un any i mostra el nombre
            * d'habitants per cada districte d'aquell any.
            */
            cout << "*******************************************\n";
            cout << "* 04: Obtenir nombre d'habitants d'un any *\n";
            cout << "*******************************************\n";
            int any;
            cout << "Any: ";
            cin >> any;
            auto habitantsDistricte = padro.obtenirNumHabitantsPerDistricte(any);
            long total = 0;
            for (size_t i = 0; i < habitantsDistricte.size(); ++i) {
                cout << "Districte " << i + 1 << "   habitants:      " << habitantsDistricte[i] << endl;
                total += habitantsDistricte[i];
            }
            cout << "TOTAL : " << total << endl;
            break;
        }
        case 5: {
            /**
             * @brief Obté el nombre d'habitants d'un any i districte especificat.
             *
             * Aquesta opció demana a l'usuari un any i un districte, i mostra
             * el nombre d'habitants per secció dins d'aquest districte i any.
             */
            cout << "*******************************************************\n";
            cout << "* 05: Obtenir nombre d'habitants d'un any i districte *\n";
            cout << "*******************************************************\n";
            int any, districte;
            cout << "Any: ";
            cin >> any;
            cout << "Districte: ";
            cin >> districte;

            if (districte < 1 || districte > 6) {
                cout << "ERROR districte " << districte << " inexistent\n";
            }
            else if (!padro.existeixAny(any)) {
                cout << "ERROR any " << any << " inexistent\n";
            }
            else {
                auto habitantsSeccio = padro.obtenirNumHabitantsPerSeccio(any, districte);
                if (habitantsSeccio.empty()) {
                    cout << "No hay habitantes registrados para el año y distrito especificados.\n";
                }
                else {
                    long total = 0;
                    for (const auto& pair : habitantsSeccio) {
                        cout << "Seccio " << pair.first << "   habitants:      " << pair.second << endl;
                        total += pair.second;
                    }
                    cout << "TOTAL : " << total << endl;
                }
            }
            break;
        }
        case 6: {
            /**
             * @brief Mostra un resum del nivell d'estudis per any.
             *
             * Aquesta opció proporciona un resum del nivell d'estudis
             * registrat per cada any.
            */
            cout << "*************************\n";
            cout << "* 06: Resum per estudis *\n";
            cout << "*************************\n";

            auto resum = padro.resumEstudis();

            for (const auto& pair : resum) {
                int any = pair.first;                 // Extraer el año
                const auto& estudis = pair.second;    // Extraer el conjunto de estudios

                cout << any << "  Estudis:";
                for (const auto& nivellEstudis : estudis) {
                    cout << " " << nivellEstudis << " --";
                }
                cout << endl;
            }

            break;
        }
        case 7: {
            /**
             * @brief Mostra el nombre d'estudis registrats per un districte.
             *
             * Aquesta opció permet a l'usuari especificar un districte i veure
             * el nombre d'estudis registrats per any.
             */
            cout << "**************************************\n";
            cout << "* 07: Nombre d'estudis per districte *\n";
            cout << "**************************************\n";
            int districte;
            cout << "Districte: ";
            cin >> districte;

            if (districte < 1 || districte > 6) {
                cout << "ERROR: Districte " << districte << " inexistent\n";
            }
            else {
                auto estudisPerAny = padro.nombreEstudisDistricte(districte);
                for (const auto& pair : estudisPerAny) {
                    int any = pair.first;          // Extraer el año
                    int numEstudis = pair.second; // Extraer el número de estudios

                    cout << "Any " << any << "  Num Estudis: " << numEstudis << endl;
                }
            }
            break;
        }
        case 8: {
            /**
             * @brief Mostra un resum del nivell d'estudis per any i districte.
             *
             * Aquesta opció proporciona un resum detallat del nivell d'estudis mitjà
             * per any i per districte.
             */
            cout << "******************************\n";
            cout << "* 08: Resum nivell d'estudis *\n";
            cout << "******************************\n";

            auto resum = padro.resumNivellEstudis();

            for (const auto& anyEntry : resum) {
                int any = anyEntry.first;
                const auto& nivellsPromig = anyEntry.second;

                cout << any << ":\n";

                for (size_t i = 0; i < nivellsPromig.size(); ++i) {
                    double promig = nivellsPromig[i].first;
                    char simbol = nivellsPromig[i].second;

                    // El nombre del distrito ya está incluido en la lógica de Padro
                    cout << "       ";
                    if (simbol == '+') {
                        cout << "+ ";
                    }
                    else if (simbol == '-') {
                        cout << "- ";
                    }
                    else {
                        cout << "  ";
                    }
                    cout << setw(30) << left << "Districte " << (i + 1)
                        << "Promig Estudis: " << fixed << setprecision(2) << promig << endl;
                }
            }

            break;
        }
        case 9: {
            /**
             * @brief Mostra un resum de les nacionalitats registrades per any.
             *
             * Aquesta opció proporciona un resum de nacionalitats
             * per a cada any, incloent-hi el nombre d'habitants de cada nacionalitat.
             */
            cout << "******************************\n";
            cout << "* 09: Resum de nacionalitats *\n";
            cout << "******************************\n";

            auto resum = padro.resumNacionalitat(); // Llamar al método corregido

            for (const auto& pair : resum) {
                int any = pair.first;                            // Año
                const auto& nacionalitats = pair.second;         // Nacionalidades

                cout << any << endl;
                for (const auto& nacionalitatPair : nacionalitats) {
                    const string& nacionalitat = nacionalitatPair.first; // Nombre de la nacionalidad
                    int habitants = nacionalitatPair.second;             // Número de habitantes

                    cout << "       " << setw(30) << left << nacionalitat
                        << ": " << setw(10) << right << habitants << endl;
                }
            }
            break;
        }
        case 10: {
            /**
             * @brief Mostra els moviments d'una comunitat específica.
             *
             * Aquesta opció permet a l'usuari introduir un codi de nacionalitat
             * i mostra els moviments d'aquesta comunitat per any i districte.
             */
            cout << "*********************************\n";
            cout << "* 10: Moviments d'una comunitat *\n";
            cout << "*********************************\n";

            int codiNacionalitat;
            cout << "Codi Nacionalitat: ";
            cin >> codiNacionalitat;

            auto moviments = padro.movimentsComunitat(codiNacionalitat);

            for (const auto& pair : moviments) {
                int any = pair.first;
                const string& districte = pair.second;

                if (districte == "No té habitants") {
                    cout << any << "              No té habitants\n";
                }
                else {
                    cout << any << "     " << districte << endl;
                }
            }

            break;
        }
        case 11: {
            /**
             * @brief Mostra un resum de les edats per districte.
             *
             * Aquesta opció proporciona un resum del promig d'edats per
             * districte en cada any registrat.
             */
            cout << "*********************\n";
            cout << "* 11: Resum d'edats *\n";
            cout << "*********************\n";

            auto resum = padro.resumEdat(); // Llamar al método para obtener el resumen

            for (const auto& pair : resum) {
                int any = pair.first;                          // Extraer el año
                const auto& dadesDistrictes = pair.second;     // Extraer los datos de los distritos

                cout << any << ":\n";
                for (const auto& districtPair : dadesDistrictes) {
                    const string& districte = districtPair.first;  // Nombre del distrito
                    double promig = districtPair.second;           // Promedio de edad

                    cout << "       " << setw(30) << left << districte
                        << "Promig Edat: " << fixed << setprecision(2) << promig << endl;
                }
            }
            break;
        }
        case 12: {
            /**
             * @brief Mostra els moviments dels vells registrats.
             *
             * Aquesta opció permet obtenir un resum dels moviments
             * de les persones grans per any i districte.
             */
            cout << "****************************\n";
            cout << "* 12: Moviments dels vells *\n";
            cout << "****************************\n";

            auto moviments = padro.movimentVells(); // Llamar al método para obtener los movimientos de los vells

            for (const auto& pair : moviments) {
                int any = pair.first;                  // Extraer el año
                const string& districte = pair.second; // Extraer el distrito

                cout << any << "    " << districte << endl;
            }
            break;
        }
        case 13: {
            /**
             * @brief Mostra el districte amb els habitants més joves.
             *
             * Aquesta opció permet obtenir el districte amb la població més jove
             * en un rang d'anys especificat per l'usuari.
             */
            cout << "******************\n";
            cout << "* 13: Més joves *\n";
            cout << "******************\n";

            int anyInicial, anyFinal;
            cout << "Any Inicial: ";
            cin >> anyInicial;
            cout << "Any Final: ";
            cin >> anyFinal;

            auto resultat = padro.mesJoves(anyInicial, anyFinal); // Llamar al método

            cout << resultat.first << "     " << resultat.second << endl;
            break;
        }
        case 14: {
            /**
             * @brief Mostra el nivell d'estudis per any, districte, edat i nacionalitat.
             *
             * Aquesta opció permet consultar el nivell d'estudis basant-se en paràmetres
             * proporcionats per l'usuari.
             */
            cout << "********************************************\n";
            cout << "* 14: Estudis any,districte, edat i nació *\n";
            cout << "********************************************\n";

            int any, districte, edat, codiNacionalitat;
            cout << "Any: ";
            cin >> any;
            cout << "Districte: ";
            cin >> districte;
            cout << "Edat: ";
            cin >> edat;
            cout << "Codi Nacionalitat: ";
            cin >> codiNacionalitat;

            auto estudis = padro.estudisEdat(any, districte, edat, codiNacionalitat); // Llamar al método

            for (const string& estudi : estudis) {
                cout << estudi << endl;
            }

            break;
        }
        case 0: { 
            cout << "Saliendo del programa. Adiós!" << endl;
            break;
        }
        default:
            cout << "Opció no vàlida.\n";
            break;
        }
        }
}




