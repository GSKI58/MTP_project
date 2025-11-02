# ifndef EINES_H
# define EINES_H
# include <string>
# include <vector>
using namespace std;
// pre : --
// post : excepcions : si cometes es cert , el primer caracter es " i no hi ha unes segones " que tanquin ,
// es genera una excepcio
// retorna : cadena entre posicio primer i seguent separador o final de linia . Si cometes es cert , quan el
// token comenca per " busca la " que ho tanca i les elimina del token (si despres de les " inicials
// es troba "" , es a dir , dues " seguides , s 'ignoren ).
string token(const string& s, char separador, bool cometes, long& primer, long& ultim);
// pre : --
// post : --
// retorna : vector <string > amb tots els components d 'una linia CSV basica ( nomes tractant separadors ). Un
// component esta format per tots els caracters entre dos separadors , excepte el primer i l 'ultim .
// El primer component esta format per tots els caracters abans del primer separador . L 'ultim
// component esta format per tots els caracters despres de l 'ultim separador .
vector <string > tokens(const string& s, char separador = ',', bool cometes = false);
# endif // LECTURA_EINES_H

