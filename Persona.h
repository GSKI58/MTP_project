/**
 * @file Persona.h
 * @brief Declaració de la classe Persona i les seves funcions associades.
 */

#ifndef PERSONA_H
#define PERSONA_H
#include "Nacionalitat.h"
#include "Estudi.h"
#include <string>
using namespace std;

/**
 * @class Persona
 * @brief Representa una persona amb informació relacionada amb el seu nivell d'estudis, nacionalitat, any de naixement i secció.
 */
class Persona
{
public:
	/**
	 * @brief Constructor de la classe Persona.
	 * @param codiNivellEstudis Codi associat al nivell d'estudis de la persona.
	 * @param nivellEstudis Nom del nivell d'estudis de la persona.
	 * @param anyNaixement Any de naixement de la persona.
	 * @param codiPaisNaixement Codi del país de naixement de la persona.
	 * @param paisNaixement Nom del país de naixement de la persona.
	 * @param seccio Secció on es troba la persona.
	 * @pre codiNivellEstudis > 0, nivellEstudis no buit, anyNaixement > 0, codiPaisNaixement > 0, paisNaixement no buit, seccio > 0.
	 * @post Crea un objecte Persona amb els valors especificats inicialitzats.
	 */
	Persona(int codiNivellEstudis, const string& nivellEstudis, int anyNaixement,
		int codiPaisNaixement, const string& paisNaixement, int seccio);
	//Pre: codiNivellEstudis > 0, nivellEstudis no buit, anyNaixement > 0, 
	//     codiPaisNaixement > 0, paisNaixement no buit, seccio > 0.
	//Post: Crea un objecte Persona amb els valors especificats inicialitzats.

	 /**
	 * @brief Obté l'any de naixement de la persona.
	 * @return Any de naixement.
	 * @pre --
	 * @post Retorna l'any de naixement de la persona.
	 */
	int obtenirAnyNaixement() const;
	//Pre: --
	//Post: Retorna l'any de naixement de la persona.

	/**
	 * @brief Obté el nom del nivell d'estudis de la persona.
	 * @return Nom del nivell d'estudis.
	 * @pre --
	 * @post Retorna el nom del nivell d'estudis de la persona.
	 */
	string obtenirNivellEstudis() const;
	//Pre: --
	//Post: Retorna el nom del nivell d'estudis de la persona.

	/**
	 * @brief Obté el codi del país de naixement de la persona.
	 * @return Codi del país de naixement.
	 * @pre --
	 * @post Retorna el codi del país de naixement de la persona.
	 */
	int obtenirCodiPaisNaixement() const;
	//Pre: --
	//Post: Retorna el codi del país de naixement de la persona.

	/**
	 * @brief Obté el nom de la nacionalitat de la persona.
	 * @return Nom de la nacionalitat.
	 * @pre --
	 * @post Retorna el nom de la nacionalitat de la persona.
	 */
	string obtenirNomNacionalitat() const;
	//Pre: --
	//Post: Retorna el nom de la nacionalitat de la persona.

	/**
	 * @brief Obté la secció on es troba la persona.
	 * @return Número de la secció.
	 * @pre --
	 * @post Retorna la secció on es troba la persona.
	 */
	int obtenirSeccio() const;
	//Pre: --
	//Post: Retorna la secció on es troba la persona.

	/**
	 * @brief Obté el codi del nivell d'estudis de la persona.
	 * @return Codi del nivell d'estudis.
	 * @pre --
	 * @post Retorna el codi del nivell d'estudis de la persona.
	 */
	int obtenirCodiNivellEstudis() const;
	//Pre: --
	//Post: Retorna el codi del nivell d'estudis de la persona.

private:
	Estudi estudi; /**< Objecte que representa el nivell d'estudis de la persona. */
	int anyNaixement; /**< Any de naixement de la persona. */
	Nacionalitat pais; /**< Objecte que representa la nacionalitat de la persona. */
	int seccio; /**< Secció on es troba la persona. */
};

#endif 