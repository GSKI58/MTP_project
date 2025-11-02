#include "Persona.h"
#include <iostream>
using namespace std;

//Constructor
Persona::Persona(int codiNivellEstudis, const string& nivellEstudis, int anyNaixement,
    int codiPaisNaixement, const string& paisNaixement, int seccio)
    : estudi(codiNivellEstudis, nivellEstudis),
    anyNaixement(anyNaixement),
    pais(codiPaisNaixement, paisNaixement), seccio(seccio)
{}

int Persona::obtenirAnyNaixement() const {
    return anyNaixement;
}

string Persona::obtenirNivellEstudis() const {
    return estudi.obtenirNom();
}

int Persona::obtenirCodiPaisNaixement() const {
    return pais.obtenirId();
}

string Persona::obtenirNomNacionalitat() const {
    return pais.obtenirNom();
}

int Persona::obtenirSeccio() const {
    return seccio;
}

int Persona::obtenirCodiNivellEstudis() const {
    return estudi.obtenirId(); 
}