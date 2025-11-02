#ifndef NACIONALITAT_H
#define	NACIONALITAT_H

#include <string>
using namespace std;

/**
 * @class Nacionalitat
 * @brief Representa una nacionalitat amb un identificador únic i un nom associat.
 */
class Nacionalitat
{
public:
	/**
	 * @brief Constructor de la classe Nacionalitat.
	 * @param id Identificador únic de la nacionalitat. Ha de ser un valor positiu.
	 * @param nom Nom de la nacionalitat. No pot estar buit.
	 * @pre id > 0, nom no buit.
	 * @post Crea un objecte Nacionalitat amb l'identificador i el nom especificats.
	 */
	Nacionalitat(int id, string nom);
	//Pre: id > 0, nom no buit.
	//Post: Crea un objecte Nacionalitat amb l'identificador i el nom especificats.

	/**
	 * @brief Obtén l'identificador de la nacionalitat.
	 * @return L'identificador únic de la nacionalitat.
	 * @pre --
	 * @post Retorna l'identificador únic de la nacionalitat.
	 */
	int obtenirId() const;
	//Pre: --
	//Post: Retorna l'identificador únic de la nacionalitat.

	/**
	 * @brief Obtén el nom de la nacionalitat.
	 * @return El nom de la nacionalitat.
	 * @pre --
	 * @post Retorna el nom de la nacionalitat.
	 */
	string obtenirNom() const;
	//Pre: --
	//Post: Retorna el nom de la nacionalitat.

	/**
	 * @brief Compara si dues nacionalitats són iguals.
	 * @param nacio Una altra nacionalitat a comparar.
	 * @return Cert si les dues nacionalitats tenen el mateix identificador; fals altrament.
	 * @pre --
	 * @post Retorna cert si les dues nacionalitats tenen el mateix identificador; altrament, retorna fals.
	 */
	bool operator==(const Nacionalitat& nacio) const;
	//Pre: --
	//Post: Retorna cert si les dues nacionalitats tenen el mateix identificador; altrament, retorna fals.
private:
	int id; ///< Identificador únic de la nacionalitat.
	string nom; ///< Nom de la nacionalitat.
};

#endif

