#include "Nacionalitat.h"
#include <iostream>
using namespace std;

Nacionalitat::Nacionalitat(int id, string nom)
	:id(id), nom(nom)
{}

int Nacionalitat::obtenirId() const {
	return id;
}

string Nacionalitat::obtenirNom() const {
	return nom;
}

bool Nacionalitat::operator==(const Nacionalitat& nacio) const {
	bool esIgual = false;
	if (id == nacio.id) {
		esIgual = true;
	}
	return esIgual;
}