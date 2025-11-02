/**
 * @file Estudi.h
 * @brief Definició de la classe Estudi.
 */

#ifndef ESTUDI_H
#define	ESTUDI_H

#include <string>
using namespace std;

/**
 * @class Estudi
 * @brief Representa un nivell d'estudi amb un identificador i un nom.
 */
class Estudi
{
public:
	/**
	 * @brief Constructor de la classe Estudi.
	 * @param id Identificador únic de l'estudi.
	 * @param nom Nom de l'estudi.
	 * @pre id > 0, nom no buit.
	 * @post Crea un objecte Estudi amb l'identificador i el nom especificats.
	 */
	Estudi(int id, string nom);
	//Pre: id > 0, nom no buit.
	//Post: Crea un objecte Estudi amb l'identificador i el nom especificats.

	/**
	 * @brief Obté l'identificador de l'estudi.
	 * @return Identificador únic de l'estudi.
	 * @pre --
	 * @post Retorna l'identificador únic de l'estudi.
	 */
	int obtenirId() const;
	//Pre: --
	//Post: Retorna l'identificador únic de l'estudi

	/**
	 * @brief Obté el nom de l'estudi.
	 * @return Nom de l'estudi.
	 * @pre --
	 * @post Retorna el nom de l'estudi.
	 */
	string obtenirNom() const;
	//Pre: --
	//Post: Retorna el nom de l'estudi.

	/**
	 * @brief Compara si dos estudis són iguals.
	 * @param estudi Objecte Estudi a comparar.
	 * @return Cert si els estudis tenen el mateix identificador, fals altrament.
	 * @pre --
	 * @post Retorna cert si els dos estudis tenen el mateix identificador; altrament, retorna fals.
	 */
	bool operator==(const Estudi& estudi) const;
	//Pre: --
	//Post: Retorna cert si els dos estudis tenen el mateix identificador; altrament, retorna fals.
private:
	int id; ///< Identificador únic de l'estudi.
	string nom; ///< Nom de l'estudi.
};

#endif

