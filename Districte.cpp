#ifndef DISTRICTE_H
#define DISTRICTE_H
#include "Districte.h"
#include <iostream>
#include <set>
using namespace std;

//Constructor
Districte::Districte() : codi(0) {}
Districte::Districte(int codiDistricte) : codi(codiDistricte){}

void Districte::afegir(int any, int codiNivellEstudis, const string& nivellEstudis,
	int anyNaixement, int codiNacionalitat, const string& nomNacionalitat, int seccio) {
	// Crear el objeto Persona con todos los parámetros
	Persona persona(codiNivellEstudis, nivellEstudis, anyNaixement, codiNacionalitat, nomNacionalitat, seccio);

	// Agregar la persona al mapa habitantsPerAny
	habitantsPerAny[any].push_back(persona);
}

long Districte::obtenirNumHabitants(int any) const {
	auto it = habitantsPerAny.find(any);
	if (it != habitantsPerAny.end()) return it->second.size();

	return 0;
}

double Districte::obtenirEdatMitjana() const {
	int sumaEdats = 0;
	int numHabitants = 0;
	for (const auto& parell : habitantsPerAny) {
		const vector<Persona>& habitants = parell.second;
		for (const Persona& persona : habitants) {
			int edat = 2024 - persona.obtenirAnyNaixement();
			sumaEdats += edat;
			++numHabitants;
		}
	}

	if (numHabitants == 0) return 0.0;

	return static_cast<double>(sumaEdats) / numHabitants;
}

vector<string> Districte::resumEstudis() const {
	return vector<string>(estudis.begin(), estudis.end());
}

vector<string> Districte::resumNacionalitats() const {
	return vector<string>(nacionalitats.begin(), nacionalitats.end());
}

long Districte::comptaEdatNacionalitat(int anyNaixement, int codiNacionalitat) const {
	long count = 0;

	for (const auto& parell : habitantsPerAny) {
		const vector<Persona>& habitants = parell.second;

		for (const Persona& persona : habitants) {
			if (persona.obtenirAnyNaixement() == anyNaixement &&
				persona.obtenirCodiPaisNaixement() == codiNacionalitat) {
				count++;
			}
		}
	}

	return count;
}

int Districte::estudisUnicsPerAny(int any) const {
	set<string> estudisUnics;

	auto it = habitantsPerAny.find(any);
	if (it != habitantsPerAny.end()) {
		//Recorre cada persona del vector
		for (const Persona& persona : it->second) {
			estudisUnics.insert(persona.obtenirNivellEstudis());
		}
	}

	return estudisUnics.size();
}
const map<int, vector<Persona>>& Districte::obtenirHabitantsPerAny() const {
	return habitantsPerAny;
}

string Districte::obtenirNom() const {
	switch (codi) {
	case 1: return "Carme, Vila-roja";
	case 2: return "Eixample, Montilivi";
	case 3: return "Santa Eugenia, Mas Xirgu";
	case 4: return "Casc Antic";
	case 5: return "Montjuic, Pont major";
	case 6: return "Sant Ponc, Domeny, Taiala";
	default: return "Districte desconegut";
	}
}
#endif