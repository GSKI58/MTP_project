#include "Padro.h"
#include "eines.h"
#include <fstream>
#include <iostream>
using namespace std;


Padro::Padro() {
    for (int i = 1; i <= 6; ++i) {
        districtes[i] = Districte(i);
    }
}

int Padro::llegirDades(const string& path) {
    ifstream f(path); // Abrir el archivo
    if (!f.is_open()) {
        cerr << "Error: No se puede abrir el archivo." << endl;
        return -1; // Retornar error si no se puede abrir el archivo
    }

    string linia;
    getline(f, linia); // Leer y descartar la cabecera del archivo
    int numLinies = 0;

    while (getline(f, linia)) {
        try {
            // Tokenizar la línea utilizando Eines::tokens
            vector<string> tokens = ::tokens(linia, ',', true);

            // Verificar que la línea tiene suficientes columnas
            if (tokens.size() < 18) {
                cerr << "Línea incompleta o mal formada: " << linia << endl;
                continue; // Pasar a la siguiente línea
            }

            // Inicializar los valores
            int any = 0, districte = 0, seccio = 0, codiNivellEstudis = 0, anyNaixement = 0, codiNacionalitat = 0;
            string nivellEstudis = tokens[5], nomNacionalitat = tokens[12];

            // Intentar convertir cada campo numérico
            try { any = stoi(tokens[0]); }
            catch (...) { any = -1; }
            try { districte = stoi(tokens[1]); }
            catch (...) { districte = -1; }
            try { seccio = stoi(tokens[2]); }
            catch (...) { seccio = -1; }
            try { codiNivellEstudis = stoi(tokens[4]); }
            catch (...) { codiNivellEstudis = -1; }
            try { anyNaixement = stoi(tokens[6]); }
            catch (...) { anyNaixement = -1; }
            try { codiNacionalitat = stoi(tokens[11]); }
            catch (...) { codiNacionalitat = -1; }

            // Si `any` o `districte` son inválidos, continuar con la siguiente línea
            if (any == -1 || districte == -1) {
                cerr << "Datos clave no válidos en línea: " << linia << endl;
                continue;
            }

            anysRegistrats.insert(any);

            // Crear objeto Persona
            Persona persona(codiNivellEstudis, nivellEstudis, anyNaixement,
                codiNacionalitat, nomNacionalitat, seccio);

            habitantsPerAny[any].push_back(persona);

            // Agregar persona al distrito correspondiente
            if (districtes.find(districte) != districtes.end()) {
                districtes[districte].afegir(any, codiNivellEstudis, nivellEstudis,
                    anyNaixement, codiNacionalitat, nomNacionalitat, seccio);
            }
            else {
                cerr << "Districte no válido en línea: " << linia << endl;
            }

            numLinies++; // Incrementar el contador de líneas procesadas
        }
        catch (const exception& e) {
            cerr << "Error procesando línea: " << linia << " - " << e.what() << endl;
            continue; // Pasar a la siguiente línea si hay un error
        }
    }

    f.close(); // Cerrar el archivo
    return numLinies; // Retornar el número de líneas procesadas correctamente
}



bool Padro::existeixAny(int any) {
    bool trobat = false;
    if (anysRegistrats.find(any) != anysRegistrats.end()) trobat = true;

    return trobat;

}

vector<long> Padro::obtenirNumHabitantsPerDistricte(int any) const {
    vector<long> habitantsPerDistricte(6, 0); //Hi ha 6 districtes 

    for (int i = 1; i <= 6; i++) {
        if (districtes.find(i) != districtes.end()){
            habitantsPerDistricte[i - 1] = districtes.find(i)->second.obtenirNumHabitants(any);
        }
    }

    return habitantsPerDistricte;
}

map<int, long> Padro::obtenirNumHabitantsPerSeccio(int any, int districte) const {
    map<int, long> habitantsPerSeccio;

    // Buscar el distrito
    auto itDistricte = districtes.find(districte);
    if (itDistricte == districtes.end()) {
        return habitantsPerSeccio; // Retorna buit si no existeix
    }

    const Districte& districteObj = itDistricte->second;

    //Obtenir habitants per any
    const auto& habitantsPerAny = districteObj.obtenirHabitantsPerAny();
    auto itAny = habitantsPerAny.find(any);
    if (itAny == habitantsPerAny.end()) {
        return habitantsPerSeccio; //Retorna buit si any no existeix
    }

    //Contar per seccio
    const vector<Persona>& habitants = itAny->second;
    for (const Persona& persona : habitants) {
        int seccio = persona.obtenirSeccio(); // Obtener sección
        habitantsPerSeccio[seccio]++;
    }

    return habitantsPerSeccio;
}

ResumEstudis Padro::resumEstudis() const {
    ResumEstudis resum;

    for (const auto& pair : habitantsPerAny) {
        int any = pair.first;
        const vector<Persona>& habitants = pair.second;

        for (const Persona& persona : habitants) {
            //Obtenim el nivell d'estudis de la persona
            string nivellEstudis = persona.obtenirNivellEstudis();

            resum[any].insert(nivellEstudis);
        }
    }
    return resum;
}

map<int, int> Padro::nombreEstudisDistricte(int districte) const {
    map<int, int> numEstudisPerAny;

    auto it = districtes.find(districte);
    if (it != districtes.end()) {
        const Districte& districteObj = it->second;

        //Recorrem els anys en districtes que tenen habitants
        for (const auto& pair : districteObj.obtenirHabitantsPerAny()) {
            int any = pair.first;

            numEstudisPerAny[any] = districteObj.estudisUnicsPerAny(any);
        }
    }
    return numEstudisPerAny;
}

ResumNivellEstudis Padro::resumNivellEstudis() const {
    ResumNivellEstudis resum;

    map<int, long> anysHabitants = obtenirNumHabitantsPerAny();

    for (const auto& entrada : anysHabitants) {
        int any = entrada.first;
        vector<pair<double, char>> nivellsPromig(6, { 0.0, ' ' });

        double maxPromig = -1.0;
        double minPromig = numeric_limits<double>::max();
        int districteMax = -1;
        int districteMin = -1;

        for (int districte = 1; districte <= 6; ++districte) {
            auto it = districtes.find(districte);
            if (it != districtes.end()) {
                const Districte& dist = it->second;
                long numHabitants = dist.obtenirNumHabitants(any);

                if (numHabitants > 0) {
                    const auto& habitantsPerAny = dist.obtenirHabitantsPerAny();
                    auto itAny = habitantsPerAny.find(any);;
                    if (itAny != dist.obtenirHabitantsPerAny().end()) {
                        const vector<Persona>& habitants = itAny->second;

                        long sumaCodisEstudis = 0;
                        for (const Persona& persona : habitants) {
                            sumaCodisEstudis += persona.obtenirCodiNivellEstudis();
                        }

                        double promig = static_cast<double>(sumaCodisEstudis) / numHabitants;
                        nivellsPromig[districte - 1].first = promig;

                        if (promig > maxPromig) {
                            maxPromig = promig;
                            districteMax = districte - 1;
                        }
                        if (promig < minPromig) {
                            minPromig = promig;
                            districteMin = districte - 1;
                        }
                    }
                }
            }
        }

        if (districteMax != -1) nivellsPromig[districteMax].second = '+';
        if (districteMin != -1) nivellsPromig[districteMin].second = '-';

        resum[any] = nivellsPromig;
    }

    return resum;
}

map<int, long> Padro::obtenirNumHabitantsPerAny() const {
    map<int, long> numHabitantsPerAny;

    for (const auto& pair : habitantsPerAny) {
        numHabitantsPerAny[pair.first] = pair.second.size();
    }

    return numHabitantsPerAny;
}

ResumNacionalitats Padro::resumNacionalitat() const {
    ResumNacionalitats resum;

    for (const auto& entrada : habitantsPerAny) {
        int any = entrada.first;
        const vector<Persona>& habitants = entrada.second;

        map<string, int> comptadorNacionalitats;

        for (const Persona& persona : habitants) {
            string nacionalitat = persona.obtenirNomNacionalitat();
            comptadorNacionalitats[nacionalitat]++;
        }

        vector<pair<string, int>> nacionalitatsOrdenades(comptadorNacionalitats.begin(), comptadorNacionalitats.end());

        sort(nacionalitatsOrdenades.begin(), nacionalitatsOrdenades.end(),
            [](const pair<string, int>& a, const pair<string, int>& b) {
                return a.second > b.second;
            });

        resum[any] = nacionalitatsOrdenades;
    }
    return resum;
}

map<int, string> Padro::movimentsComunitat(int codiNacionalitat) const {
    map<int, string> resultat;

    // Iteramos sobre todos los años registrados
    for (int any : anysRegistrats) {
        string districteMax = "No té habitants"; // Inicializamos con un valor predeterminado
        long maxHabitants = 0;                  // Máximo número de habitantes encontrado

        // Iteramos sobre todos los distritos
        for (const auto& pair : districtes) {
            const Districte& districte = pair.second;

            // Obtenemos los habitantes del distrito en el año especificado
            auto itAny = districte.obtenirHabitantsPerAny().find(any);
            if (itAny != districte.obtenirHabitantsPerAny().end()) {
                const vector<Persona>& habitants = itAny->second;

                // Contamos los habitantes de la nacionalidad especificada
                long count = 0;
                for (const Persona& persona : habitants) {
                    if (persona.obtenirCodiPaisNaixement() == codiNacionalitat) {
                        count++;
                    }
                }

                // Si el distrito actual tiene más habitantes, lo actualizamos
                if (count > maxHabitants) {
                    maxHabitants = count;
                    districteMax = districte.obtenirNom(); // Obtenemos el nombre del distrito
                }
            }
        }

        // Guardamos el resultado para el año actual
        resultat[any] = districteMax;
    }

    return resultat;
}


ResumEdat Padro::resumEdat() const {
    ResumEdat resum;

    for (const auto& entrada : habitantsPerAny) {
        int any = entrada.first;

        vector<pair<string, double>> edatPromigDistricte;

        for (const auto& entradaDistricte : districtes) {
            int districteNum = entradaDistricte.first;
            const Districte& districte = entradaDistricte.second;

            long sumaEdats = 0;
            long numHabitants = 0;

            for (const Persona& persona : districte.obtenirHabitantsPerAny().at(any)) {//Falta rectificar
                int edat = any - persona.obtenirAnyNaixement();
                sumaEdats += edat;
                numHabitants++;
            }

            if (numHabitants > 0) {
                double promigEdat = static_cast<double>(sumaEdats) / numHabitants;
                edatPromigDistricte.push_back({ districte.obtenirNom(), promigEdat});
            }
        }
        sort(edatPromigDistricte.begin(), edatPromigDistricte.end(),
            [](const pair<string, double>& a, const pair<string, double>& b) {
                return a.second < b.second; // ordre ascendent
            });

        resum[any] = edatPromigDistricte;
    }
    return resum;
}

map<int, string> Padro::movimentVells() const {
    map<int, string> resum;

    for (const auto& entrada : habitantsPerAny) {
        int any = entrada.first;

        double maxEdatPromig = 0.0;
        string districteMax;

        for (const auto& districteEntrada : districtes) {
            int districteNum = districteEntrada.first;
            const Districte& districte = districteEntrada.second;

            long sumaEdats = 0;
            long numHabitants = 0;

            auto it = districte.obtenirHabitantsPerAny().find(any);
            if (it != districte.obtenirHabitantsPerAny().end()) {
                for (const Persona& persona : it->second) {
                    int edat = any - persona.obtenirAnyNaixement();
                    sumaEdats += edat;
                    numHabitants++;
                }

                if (numHabitants > 0) {
                    double edatPromig = static_cast<double> (sumaEdats) / numHabitants;

                    if (edatPromig > maxEdatPromig) {
                        maxEdatPromig = edatPromig;
                        districteMax = districte.obtenirNom();
                    }
                }
            }
        }
        resum[any] = districteMax;
    }
    return resum;
}

pair<string, long> Padro::mesJoves(int anyInicial, int anyFinal) const {
    pair<string, long> resultat{"",0 };
    long maxIncrement = 0;

    for (const auto& entradaDistricte : districtes){
        const Districte& districte = entradaDistricte.second;

        long jovesInicials = 0;
        long jovesFinals = 0;

        auto itInicial = districte.obtenirHabitantsPerAny().find(anyInicial);
        if (itInicial != districte.obtenirHabitantsPerAny().end()) {
            for (const Persona& persona : itInicial->second) {
                int edat = anyInicial - persona.obtenirAnyNaixement();
                if (edat >= 20 and edat <= 30) {
                    jovesInicials++;
                }
            }
                
        }

        auto itFinal = districte.obtenirHabitantsPerAny().find(anyFinal);
        if (itFinal != districte.obtenirHabitantsPerAny().end()){
            for (const Persona& persona : itFinal->second) {
                int edat = anyFinal - persona.obtenirAnyNaixement();
                if (edat >= 20 and edat <= 30) {
                    jovesFinals++;
                }
            }
        }

        long increment = jovesFinals - jovesInicials;

        if (increment > maxIncrement || resultat.first == "") {
            maxIncrement = increment;
            resultat.first = districte.obtenirNom();
            resultat.second = increment;
        }

    }
    return resultat;
}

list<string> Padro::estudisEdat(int any, int districte, int edat, int codiNacionalitat) const {
    list<string> estudisResultat;
    set<string> estudisUnics;

    auto itDistricte = districtes.find(districte);
    if (itDistricte != districtes.end()) {
        const Districte& districteObj = itDistricte->second;

        auto itAny = districteObj.obtenirHabitantsPerAny().find(any);
        if (itAny != districteObj.obtenirHabitantsPerAny().end()) {
            const vector<Persona>& habitants = itAny->second;

            for (const Persona& persona : habitants) {
                int edatPersona = any - persona.obtenirAnyNaixement();
                if (edatPersona == edat and persona.obtenirCodiPaisNaixement()==codiNacionalitat) {
                    estudisUnics.insert(persona.obtenirNivellEstudis());
                }
            }

        }
    }
    estudisResultat.assign(estudisUnics.begin(), estudisUnics.end());
    return estudisResultat;
}
//PRIVATE
    void Padro::afegirAny(int any, const vector<Persona>& persones) {
        habitantsPerAny[any] = persones;
        anysRegistrats.insert(any);
    }