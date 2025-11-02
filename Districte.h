/**
 * @file Districte.h
 * @brief Declaració de la classe Districte per gestionar la informació dels districtes.
 */

#ifndef DISTRICTA_H
#define	DISTRICTA_H
#include <vector>
#include <list>
#include <string>
#include "Persona.h"
#include <map>
using namespace std;

/**
 * @class Districte
 * @brief Classe que representa un districte i gestiona la seva informació relacionada amb habitants, estudis i nacionalitats.
 */
class Districte
{
public:

	/**
	 * @brief Constructor per defecte.
	 * @pre --
	 * @post Crea un objecte Districte sense inicialitzar el codi del districte.
	 */
	Districte();
	//Pre: --
	//Post: Crea un objecte Districte sense inicialitzar el codi del districte.

	 /**
	 * @brief Constructor amb inicialització del codi del districte.
	 * @param codiDistricte Codi del districte (1-6).
	 * @pre codiDistricte pertany a [1, 6].
	 * @post Crea un objecte Districte amb el codi especificat inicialitzat.
	 */
	Districte(int codiDistricte);
	//Pre: codiDistricte pertany a [1, 6].
	//Post: Crea un objecte Districte amb el codi especificat inicialitzat.

	/**
	 * @brief Afegeix una persona al districte.
	 * @param any Any d'inscripció de la persona.
	 * @param codiNivellEstudis Codi del nivell d'estudis.
	 * @param nivellEstudis Descripció del nivell d'estudis.
	 * @param anyNaixement Any de naixement de la persona.
	 * @param codiNacionalitat Codi de la nacionalitat.
	 * @param nomNacionalitat Nom de la nacionalitat.
	 * @param seccio Secció del districte.
	 * @pre any > 0, codiNivellEstudis > 0, nivellEstudis no buit, anyNaixement > 0,
	 *      codiNacionalitat > 0, nomNacionalitat no buit, seccio > 0.
	 * @post Afegeix una persona al districte en l’any i la secció especificats amb els seus detalls.
	 */
	void afegir(int any, int codiNivellEstudis, const string& nivellEstudis, int
		anyNaixement, int codiNacionalitat, const string& nomNacionalitat, int seccio);
	//Pre: any > 0, codiNivellEstudis > 0, nivellEstudis no buit, anyNaixement > 0, 
	//     codiNacionalitat > 0, nomNacionalitat no buit, seccio > 0.
	//Post: Afegeix una persona al districte en l’any i la secció especificats amb els seus detalls.
	//      Actualitza el registre de persones al mapa habitantsPerAny.

	 /**
	 * @brief Obté el nombre d'habitants d'un any específic.
	 * @param any Any d'interès.
	 * @return Nombre d'habitants registrats a l'any especificat.
	 * @pre L’objecte Districte ha d’estar inicialitzat correctament.
	 * @post Retorna el nombre d’habitants registrats a l’any especificat.
	 */
	long obtenirNumHabitants(int any) const;
	//Pre: L’objecte Districte ha d’estar inicialitzat correctament.
	//Post: Retorna el nombre d’habitants registrats a l’any especificat.

	/**
	 * @brief Calcula l'edat mitjana dels habitants.
	 * @return Edat mitjana dels habitants registrats al districte.
	 * @pre L’objecte Districte ha d’estar inicialitzat correctament.
	 * @post Retorna la mitjana d’edat dels habitants registrats al districte.
	 */
	double obtenirEdatMitjana() const;
	//Pre: L’objecte Districte ha d’estar inicialitzat correctament.
	//Post: Retorna la mitjana d’edat dels habitants registrats al districte.

	/**
	 * @brief Obté un resum dels nivells d'estudis únics.
	 * @return Vector amb els nivells d’estudis únics registrats al districte.
	 * @pre L’objecte Districte ha d’estar inicialitzat correctament.
	 * @post Retorna un vector amb els nivells d’estudis únics registrats al districte.
	 */
	vector<string> resumEstudis() const;
	//Pre: L’objecte Districte ha d’estar inicialitzat correctament.
	//Post: Retorna un vector amb els nivells d’estudis únics registrats al districte.

	/**
	 * @brief Obté un resum de les nacionalitats úniques.
	 * @return Vector amb les nacionalitats úniques registrades al districte.
	 * @pre L’objecte Districte ha d’estar inicialitzat correctament.
	 * @post Retorna un vector amb les nacionalitats úniques registrades al districte.
	 */
	vector<string> resumNacionalitats() const;
	//Pre: L’objecte Districte ha d’estar inicialitzat correctament.
	//Post: Retorna un vector amb les nacionalitats úniques registrades al districte.

	/**
	 * @brief Compta el nombre d'habitants d'una edat i nacionalitat especificades.
	 * @param anyNaixement Any de naixement dels habitants.
	 * @param codiNacionalitat Codi de la nacionalitat.
	 * @return Nombre d'habitants que compleixen amb les condicions especificades.
	 * @pre anyNaixement i codiNacionalitat han de correspondre a habitants registrats.
	 * @post Retorna el nombre d’habitants que compleixen amb l’any de naixement i nacionalitat especificats.
	 */
	long comptaEdatNacionalitat(int anyNaixement, int codiNacionalitat) const;
	//Pre: anyNaixement i codiNacionalitat han de correspondre a habitants registrats.
	//Post: Retorna el nombre d’habitants que compleixen amb l’any de naixement i nacionalitat especificats.

	/**
	 * @brief Obté els habitants registrats per any.
	 * @return Mapa amb els anys i els vectors de persones registrades al districte.
	 * @pre L’objecte Districte ha d’estar inicialitzat correctament.
	 * @post Retorna un mapa amb els anys i els vectors de persones registrades al districte.
	 */
	const map<int, vector<Persona>>& obtenirHabitantsPerAny() const;
	//Pre: L’objecte Districte ha d’estar inicialitzat correctament.
	//Post: Retorna un mapa amb els anys i els vectors de persones registrades al districte.

	/**
	 * @brief Compta el nombre d'estudis únics d'un any.
	 * @param any Any d'interès.
	 * @return Nombre d'estudis únics registrats per a l'any especificat.
	 * @pre any ha de ser vàlid i estar registrat al districte.
	 * @post Retorna el nombre d’estudis únics registrats per a l’any especificat.
	 */
	int estudisUnicsPerAny(int any) const;
	//Pre: any ha de ser vàlid i estar registrat al districte.
	//Post: Retorna el nombre d’estudis únics registrats per a l’any especificat.

	/**
	 * @brief Obté el nom del districte basat en el seu codi.
	 * @return Nom del districte.
	 * @pre L’objecte Districte ha d’estar inicialitzat correctament i codi ha de ser vàlid.
	 * @post Retorna el nom del districte basat en el seu codi.
	 */
	string obtenirNom() const;
	//Pre: L’objecte Districte ha d’estar inicialitzat correctament i codi ha de ser vàlid.
	//Post: Retorna el nom del districte basat en el seu codi.

private:
	map<int, vector<Persona>> habitantsPerAny; /**< Mapa dels anys amb vectors de persones registrades. */
	list<string> estudis; /**< Llista dels nivells d’estudis únics al districte. */
	list<string> nacionalitats; /**< Llista de les nacionalitats úniques al districte. */
	int codi;/**< Codi identificador del districte. */
};

#endif
