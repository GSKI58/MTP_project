#include "Estudi.h"
#include <iostream>
using namespace std;

//Constructor
Estudi::Estudi(int id, string nom)
	: id(id), nom(nom)
{}

int Estudi::obtenirId() const {
	return id;
}

string Estudi::obtenirNom() const {
	return nom;
}

bool Estudi::operator==(const Estudi& estudi) const {
	bool esIgual = false;
	if (id == estudi.id) esIgual = true;

	return esIgual;
}
