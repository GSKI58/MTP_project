#ifndef PADRO_H
#define PADRO_H
#include <vector>
#include <list>
#include <string>
#include "eines.h"
#include "Districte.h"
#include "Nacionalitat.h"
#include "Estudi.h"
#include <utility>
#include <map>
#include <set>
#include <algorithm>
#include <iomanip>
#include <limits>
using namespace std;

using ResumEdat = map<int, vector<pair<string, double>>>;
using ResumNivellEstudis = map<int, vector<pair<double, char>>>;
using ResumNacionalitats = map<int, vector<pair<string, int>>>;
using ResumEstudis = map<int, set<string>>;

/**
 * @class Padro
 * @brief Representa el padró d'habitants amb diverses funcionalitats per gestionar dades.
 */

class Padro
{
public:
	/**
	 * @brief Constructor de la classe Padro.
	 * @pre Cert.
	 * @post Crea un objecte Padro amb districtes inicialitzats.
	 */
	Padro();
	//Pre: cert
	//Post: Inicialitza un objecte Padro buit

	/**
	 * @brief Llegeix dades d'un fitxer i les carrega al Padro.
	 * @param path Camí del fitxer a carregar.
	 * @return El nombre de línies llegides o -1 en cas d'error.
	 * @pre El fitxer conté dades en format vàlid.
	 * @post Les dades es carreguen al Padro i els anys s'actualitzen.
	 */
	int llegirDades(const string& path);
	//Pre: El fitxer amb el path existeix i amb el format correcte
	//Post: Llegeix les dades del fitxer i les carrega a l'objecte Padro

	/**
	* @brief Verifica si un any existeix en el padró.
	* @param any L'any a verificar.
	 * @return Cert si l'any existeix, fals en cas contrari.
	 * @pre Cert.
	 * @post Cert si any existeix i fals si no existeix.
	 */
	bool existeixAny (int any);
	//Pre: cert
	//Post: cert si any existeix i fals si no existeix

	/**
	* @brief Obté el nombre d'habitants per cada any registrat.
	* @return Un map on la clau és l'any i el valor és el nombre d'habitants.
	* @pre Cert.
	* @post Retorna un map amb el nombre d'habitants per any.
	*/
	map<int, long> obtenirNumHabitantsPerAny() const;
	//Pre: cert
	//Post: Reetorna un map amb el nombre d'habitants per any

	/**
	* @brief Obté el nombre d'habitants per districte per a un any concret.
	* @param any L'any registrat al padró.
	* @return Un vector on cada element correspon al nombre d'habitants en un districte.
	* @pre L'any està registrat al padró.
	* @post Retorna un vector amb el nombre d'habitants per districte per a un any.
	*/
	vector<long> obtenirNumHabitantsPerDistricte(int any) const;
	//Pre: 'any registrat al padro
	//Post: Retorna un vector amb el nombre d'habitants per districte per a un any

	/**
	* @brief Obté el nombre d'habitants per secció dins d'un districte en un any.
	* @param any L'any registrat al padró.
	* @param districte El districte vàlid (1-6).
	* @return Un map on la clau és la secció i el valor és el nombre d'habitants.
	* @pre Any i districte vàlids (registrats al padró).
	* @post Retorna un map amb el nombre d'habitants per secció per al districte i any indicats.
	*/
	map<int, long> obtenirNumHabitantsPerSeccio(int any, int districte) const;
	//Pre: any i districte vàlids (registrats al padro)
	//Post: Retorna un map amb el nombre d'habitants per secció per al districte i any indicats.

	/**
	 * @brief Genera un resum dels nivells d'estudis per cada any.
	 * @return Un ResumEstudis que conté, per a cada any, els diferents nivells d'estudis presents.
	 * @pre Cert.
	 * @post Retorna un ResumEstudis amb, per a cada any, els diferents nivells d'estudis presents.
	 */
	ResumEstudis resumEstudis() const;
	// Pre: Cert.
	// Post: Retorna un ResumEstudis amb, per a cada any, els diferents nivells d'estudis presents

	/**
	 * @brief Genera un resum de les edats promig per districte i any.
	 * @return Un ResumEdat que conté, per a cada any, els districtes i les seves edats promig.
	 * @pre Cert.
	 * @post Retorna un ResumEdat amb, per a cada any, els districtes i les seves edats promig.
	 */
	ResumEdat resumEdat() const;
	// Pre: Cert.
	// Post: Retorna un ResumEdat amb, per a cada any, els districtes i les seves edats promig.

	/**
	 * @brief Obté el nombre d'estudis diferents per any en un districte.
	 * @param districte El districte vàlid (1-6).
	 * @return Un map on la clau és l'any i el valor és el nombre d'estudis diferents.
	 * @pre 'Districte' és un valor vàlid (1-6).
	 * @post Retorna un map amb el nombre d'estudis diferents per any al districte indicat.
	 */
	map<int, int> nombreEstudisDistricte(int districte) const;
	// Pre: 'districte' és un valor vàlid (1-6).
	// Post: Retorna un map amb el nombre d'estudis diferents per any al districte indicat.

	/**
	 * @brief Genera un resum del nivell d'estudis per any.
	 * @return Un ResumNivellEstudis que conté, per a cada any, els nivells d'estudis i les seves classificacions.
	 * @pre Cert.
	 * @post Retorna un ResumNivellEstudis amb, per a cada any, els nivells d'estudis i les seves classificacions.
	 */
	ResumNivellEstudis resumNivellEstudis() const;
	// Pre: Cert.
	// Post: Retorna un ResumNivellEstudis amb, per cada any, el promig d'estudis per districte, 
	// marcant el districte amb el promig més alt (+) i el més baix (-).

	/**
	 * @brief Retorna un resum de les nacionalitats presents al padró.
	 * @return Un ResumNacionalitats amb, per a cada any, les nacionalitats presents
	 *         i el nombre d'habitants per nacionalitat, ordenats per quantitat.
	 * @pre Cert.
	 * @post Retorna un ResumNacionalitats amb les dades detallades de cada any.
	 */
	ResumNacionalitats resumNacionalitat() const;
	// Pre: Cert.
	// Post: Retorna un ResumNacionalitats amb, per a cada any, les nacionalitats presents i 
	// el nombre d'habitants per nacionalitat ordenats per quantitat.

	/**
	 * @brief Retorna el districte amb més habitants d'una nacionalitat especificada per cada any.
	 * @param codiNacionalitat El codi de la nacionalitat a analitzar.
	 * @return Un map on cada entrada correspon a un any i el districte amb més habitants d'aquesta nacionalitat.
	 *         Si no hi ha habitants d'aquesta nacionalitat en un any determinat, retorna "No té habitants".
	 * @pre 'codiNacionalitat' és vàlid.
	 * @post Per a cada any, retorna el districte amb més habitants de la nacionalitat especificada o
	 *       "No té habitants" si no hi ha dades disponibles.
	 */
	map<int, string> movimentsComunitat(int codiNacionalitat) const;
	// Pre: 'codiNacionalitat' és vàlid.
	// Post: Retorna un map que, per cada any, indica el districte amb més habitants de la 
	// nacionalitat especificada. Si no hi ha habitants, retorna "No té habitants".

	/**
	 * @brief Retorna el districte més envellit per cada any.
	 * @return Un map on cada entrada correspon a un any i el districte amb l'edat mitjana més elevada.
	 * @pre Cert.
	 * @post Retorna el districte amb la població més envellida per a cada any.
	 */
	map<int, string> movimentVells() const;
	// Pre: Cert.
	// Post: Retorna un map que, per cada any, indica el districte amb la població més envellida.

	/**
	 * @brief Identifica el districte amb l'increment més gran d'habitants joves (20-30 anys) en un interval de temps.
	 * @param anyInicial Any inicial de l'interval.
	 * @param anyFinal Any final de l'interval.
	 * @return Un pair amb el nom del districte i l'increment d'habitants joves en l'interval especificat.
	 * @pre 'anyInicial' <= 'anyFinal', i ambdós anys són vàlids.
	 * @post Retorna el districte amb l'increment més gran d'habitants joves en el període indicat.
	 */
	pair<string, long> mesJoves(int anyInicial, int anyFinal) const;
	// Pre: 'anyInicial' <= 'anyFinal', i ambdós anys són vàlids.
	// Post: Retorna un pair amb el nom del districte i l'increment d'habitants joves (20-30 anys) 
	// entre els anys inicial i final, on l'increment ha estat més gran.

	/**
	 * @brief Retorna una llista d'estudis d'habitants que compleixen amb les condicions especificades.
	 * @param any L'any en què es busca.
	 * @param districte El districte on es busca.
	 * @param edat L'edat dels habitants.
	 * @param codiNacionalitat El codi de la nacionalitat dels habitants.
	 * @return Una llista amb els noms dels estudis dels habitants que compleixen les condicions.
	 * @pre 'any', 'districte' i 'edat' són vàlids. 'codiNacionalitat' és vàlid.
	 * @post Retorna una llista d'estudis dels habitants que compleixen amb les condicions indicades.
	 */
	list<string> estudisEdat(int any, int districte, int edat, int codiNacionalitat) const;
	// Pre: 'any', 'districte' i 'edat' són vàlids. 'codiNacionalitat' és vàlid.
	// Post: Retorna una llista d'estudis (nom) dels habitants que compleixen amb les condicions 
	// indicades.
private:
	/**
	 * @brief Mapa d'anys amb els habitants registrats en cada any.
	 *
	 * Cada clau del mapa representa un any, i el valor associat és un vector
	 * d'objectes `Persona` que conté la informació de tots els habitants registrats aquell any.
	 */
	map<int, vector<Persona>> habitantsPerAny; 

	/**
	 * @brief Mapa de districtes gestionats pel padró.
	 *
	 * Cada clau del mapa és un codi de districte (de l'1 al 6), i el valor és
	 * un objecte `Districte` que conté tota la informació associada al districte.
	 */
	map<int, Districte> districtes;

	/**
	 * @brief Mapa de nacionalitats registrades al padró.
	 *
	 * Cada clau del mapa és un codi de nacionalitat, i el valor és un objecte
	 * `Nacionalitat` que conté la informació associada a aquella nacionalitat.
	 */
	map<int, Nacionalitat> nacionalitats;   

	/**
	 * @brief Mapa de nivells d'estudis registrats al padró.
	 *
	 * Cada clau del mapa és un codi d'estudi, i el valor és un objecte `Estudi`
	 * que conté informació sobre el nivell d'estudis associat.
	 */
	map<int, Estudi> estudis;

	/**
	 * @brief Conjunt dels anys registrats al padró.
	 *
	 * Emmagatzema els anys en què hi ha dades registrades, per facilitar les consultes
	 * sobre si un any és vàlid o no.
	 */
	set<int> anysRegistrats;

	/**
	 * @brief Afegeix un nou any i la seva llista d'habitants al padró.
	 * @param any Any que es vol afegir.
	 * @param persones Llista d'objectes Persona corresponents a l'any indicat.
	 * @pre Cert.
	 * @post L'any i la llista d'habitants s'han afegit al padró.
	 */
	void afegirAny(int any, const vector<Persona>& Persona);
};
#endif
