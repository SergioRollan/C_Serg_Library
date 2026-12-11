/*****************************************************************************************************************/
/*****************************************************************************************************************/
/********************************** BIBLIOTECA DE FUNCIONES DE C, CÓDIGO FUENTE **********************************/
/**********************************     AUTOR: SERGIO JUAN ROLLÁN MORALEJO      **********************************/
/**********************************              VERSIÓN NO: 5.1                **********************************/
/**********************************      FECHA DE PUBLICACIÓN: 03-07-2022       **********************************/
/**********************************     FECHA DE ACTUALIZACIÓN: 09-12-2026      **********************************/
/*****************************************************************************************************************/
/*****************************************************************************************************************/
#include "sergioteca.h"
#include <conio.h>





/**********************************funciones*********************************************/

/**
 * Imprime la línea por pantalla y pregunta al usuario hasta
 * que teclee una 'y' o una 'n', mayúscula o minúscula. 
 * @param s (string): cadena de caracteres que se imprimirá por pantalla para realizar la pregunta.
 * @return TRUE en caso de que se teclee 'y', FALSE en caso de que se teclee 'n'.
 * @example boolean b = yesOrNo("¿Seguro que quieres terminar el programa?");
 */
boolean yesOrNo(string s)
{
	char c;
	printf("%s", s);
	printf("(Y/N): ");
	
	scanf("%c%*c", &c);
	c=toupper(c);
	
	while(c!='Y'&&c!='N')
	{
		printf("(Y/N): ");
		scanf("%c%*c", &c);
		c=toupper(c);
	}
	
	return (c=='Y')?TRUE:FALSE;
	
}

/**
 * Imprime el mensaje recibido y muestra una lista de opciones entre corchetes separadas por coma.
 * Pide al usuario que escriba una de las opciones (ignorando mayúsculas/minúsculas) y la devuelve como string.
 * Repite la pregunta hasta que se introduzca una opción válida.
 * @param s (string): mensaje a mostrar al usuario.
 * @param opciones (const char **): array de strings con las opciones válidas.
 * @param numOpciones (int): número de opciones en el array.
 * @return string igual al de la opción elegida (puntero a memoria estática interna, no liberar).
 * @example string res = elegirOpcion("Elige color", (const char*[]){"rojo","azul","verde"}, 3);
 */
string elegirOpcion(string s, const char **opciones, int numOpciones) {
    static char buffer[128];
    int valido = 0;
    do {
        printf("%s [", s);
        for (int i = 0; i < numOpciones; i++) {
            printf("%s%s", opciones[i], (i < numOpciones-1) ? ", " : "]: ");
        }
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            buffer[0] = '\0';
        } else {
            size_t len = strlen(buffer);
            if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';
        }
        for (int i = 0; i < numOpciones; i++) {
            if (strcasecmp(buffer, opciones[i]) == 0) {
                valido = 1;
                break;
            }
        }
        if (!valido) printf("Opción no válida. Inténtalo de nuevo.\n");
    } while (!valido);
    return buffer;
}

/**
 * Lee una cadena de la entrada estándar y la devuelve como string.
 * @param u Puntero a string donde se almacenará la cadena (debe estar a NULL o memoria suficiente).
 * @param s Mensaje a mostrar.
 * @param i Longitud máxima de la cadena.
 * @return El string leído (puntero a memoria interna, no liberar).
 * @example string s = leerString(NULL, "Introduce un string: ", 10); // s = "Hola mundo"
 */
string leerString(string u, string s, int i)
{
	u=malloc(sizeof(char)*(i+1));
	int j;
	string r = malloc((i+1) * sizeof(char));
	if (r == NULL) return NULL;
	printf("%s", s);
	NUEVA_LINEA;
	fgets(r, i, stdin);
	for (j = 0; j < i; j++) if (r[j] == '\0') break; else u[j] = r[j];
	u[j] = '\0';
	return u;
}

/**
 * Lee un entero de la entrada estándar y lo devuelve.
 * @param a Valor inicial (no usado, solo por compatibilidad).
 * @param s Mensaje a mostrar.
 * @return El entero leído.
 * @example int a = leerInt(0, "Introduce un entero: "); // a = 10
 */
int leerInt(int a, string s)
{
	printf("%s", s);
	NUEVA_LINEA;
	scanf("%d%*c", &a);
	return a;
}

/**
 * Lee un long de la entrada estándar y lo devuelve.
 * @param a Valor inicial (no usado, solo por compatibilidad).
 * @param s Mensaje a mostrar.
 * @return El long leído.
 * @example long a = leerLong(0, "Introduce un long: "); // a = 1000000000
 */
long leerLong(long a, string s)
{
	printf("%s", s);
	NUEVA_LINEA;
	scanf("%ld%*c", &a);
	return a;
}

/**
 * Lee un float de la entrada estándar y lo devuelve.
 * @param a Valor inicial (no usado, solo por compatibilidad).
 * @param s Mensaje a mostrar.
 * @return El float leído.
 * @example float a = leerFloat(0.0f, "Introduce un float: "); // a = 3.14f
 */
float leerFloat(float a, string s)
{
	printf("%s", s);
	NUEVA_LINEA;
	scanf("%f%*c", &a);
	return a;
}

/**
 * Lee un double de la entrada estándar y lo devuelve.
 * @param a Valor inicial (no usado, solo por compatibilidad).
 * @param s Mensaje a mostrar.
 * @return El double leído.
 * @example double a = leerDouble(0.0, "Introduce un double: "); // a = 3.14
 */
double leerDouble(double a, string s)
{
	printf("%s", s);
	NUEVA_LINEA;
	scanf("%lf%*c", &a);
	return a;
}
/**
 * Lee un entero de la entrada estándar sin mostrar los caracteres tecleados.
 * @param a Valor inicial (no usado, solo por compatibilidad).
 * @param s Mensaje a mostrar.
 * @return El entero leído.
 * @example int a = leerPasswordInt(0, "Introduce un entero: "); // a = 10
 */
int leerPasswordInt(int a, string s) {
    printf("%s", s);
    NUEVA_LINEA;
    char buf[32];
    int idx = 0, c;
    while ((c = getch()) != '\r' && c != '\n' && idx < 31) {
        if (c == 8 || c == 127) { if (idx > 0) idx--; }
        else if (c >= '0' && c <= '9' || (c == '-' && idx == 0)) buf[idx++] = (char)c;
    }
    buf[idx] = '\0';
    return atoi(buf);
}

/**
 * Lee un long de la entrada estándar sin mostrar los caracteres tecleados.
 * @param a Valor inicial (no usado).
 * @param s Mensaje a mostrar.
 * @return El long leído.
 * @example long a = leerPasswordLong(0, "Introduce un long: "); // a = 1000000000
 */
long leerPasswordLong(long a, string s) {
    printf("%s", s);
    NUEVA_LINEA;
    char buf[32];
    int idx = 0, c;
    while ((c = getch()) != '\r' && c != '\n' && idx < 31) {
        if (c == 8 || c == 127) { if (idx > 0) idx--; }
        else if ((c >= '0' && c <= '9') || (c == '-' && idx == 0)) buf[idx++] = (char)c;
    }
    buf[idx] = '\0';
    return atol(buf);
}

/**
 * Lee un float de la entrada estándar sin mostrar los caracteres tecleados.
 * @param a Valor inicial (no usado).
 * @param s Mensaje a mostrar.
 * @return El float leído.
 * @example float a = leerPasswordFloat(0.0f, "Introduce un float: "); // a = 3.14f
 */
float leerPasswordFloat(float a, string s) {
    printf("%s", s);
    NUEVA_LINEA;
    char buf[32];
    int idx = 0, c, punto = 0;
    while ((c = getch()) != '\r' && c != '\n' && idx < 31) {
        if (c == 8 || c == 127) { if (idx > 0) { if (buf[idx-1] == '.') punto = 0; idx--; } }
        else if ((c >= '0' && c <= '9') || (c == '-' && idx == 0)) buf[idx++] = (char)c;
        else if (c == '.' && !punto) { buf[idx++] = '.'; punto = 1; }
    }
    buf[idx] = '\0';
    return (float)atof(buf);
}

/**
 * Lee un double de la entrada estándar sin mostrar los caracteres tecleados.
 * @param a Valor inicial (no usado).
 * @param s Mensaje a mostrar.
 * @return El double leído. 
 * @example double a = leerPasswordDouble(0.0, "Introduce un double: "); // a = 3.14
 */
double leerPasswordDouble(double a, string s) {
    printf("%s", s);
    NUEVA_LINEA;
    char buf[64];
    int idx = 0, c, punto = 0;
    while ((c = getch()) != '\r' && c != '\n' && idx < 63) {
        if (c == 8 || c == 127) { if (idx > 0) { if (buf[idx-1] == '.') punto = 0; idx--; } }
        else if ((c >= '0' && c <= '9') || (c == '-' && idx == 0)) buf[idx++] = (char)c;
        else if (c == '.' && !punto) { buf[idx++] = '.'; punto = 1; }
    }
    buf[idx] = '\0';
    return atof(buf);
}

/**
 * Lee una cadena de la entrada estándar sin mostrar los caracteres tecleados (muestra asteriscos si mostrarAsteriscos es true).
 * @param u Puntero a string donde se almacenará la cadena (debe estar a NULL o memoria suficiente).
 * @param s Mensaje a mostrar.
 * @param i Longitud máxima de la cadena.
 * @param mostrarAsteriscos true si el usuario desea que se muestren asteriscos al teclear, false para no mostrar nada.
 * @return El string leído (puntero a memoria interna, no liberar).
 * @example string s = leerPasswordString(NULL, "Introduce un string: ", 10, true); // s = "Hola mundo"
 */
string leerPasswordString(string u, string s, int i, boolean mostrarAsteriscos) {
    printf("%s", s);
    NUEVA_LINEA;
    static char buf[256];
    int idx = 0, c;
    while ((c = getch()) != '\r' && c != '\n' && idx < i-1) {
        if (c == 8 || c == 127) { if (idx > 0) { idx--; printf("\b \b"); fflush(stdout); } }
        else if (c >= 32 && c <= 126) { buf[idx++] = (char)c; if (mostrarAsteriscos == TRUE) printf("*"); fflush(stdout); }
    }
    buf[idx] = '\0';
    printf("\n");
    if (u) strncpy(u, buf, i);
    return buf;
}

void printInt(int a){fprintf(stdout,"%d",a);}
void printLong(long a){fprintf(stdout,"%ld",a);}
void printFloat(float a){fprintf(stdout,"%f",a);}
void printDouble(double a){fprintf(stdout,"%lf",a);}
void printString(string a){fprintf(stdout,"%s",a);}
void errPrintInt(int a){fprintf(stderr,"%d",a);}
void errPrintLong(long a){fprintf(stderr,"%ld",a);}
void errPrintFloat(float a){fprintf(stderr,"%f",a);}
void errPrintDouble(double a){fprintf(stderr,"%lf",a);}
void errPrintString(string a){fprintf(stderr,"%s",a);}

/**
 * Calcula el número entero más cercano al número real dado.
 * @param f (float): número real que se va a aproximar
 * @return el número entero más cercano al real recibido.
 * @example int a = aproximar(6.67); // a=7;
 */
int aproximar(float f){ return (((int)(f+0.5))>=(((int)f)+1)) ? ((int)f)+1 : (int)f;}

/**
 * Calcula un número aleatorio entre 2 reales dados con un número de cifras decimales
 * @param inf (double): número real que será siempre menor que el número generado por la función
 * @param sup (double): número real que será siempre mayor que el número generado por la función
 * @param prec(int): nivel de precisión ('2' serán centésimas, '3' serán milésimas, etc)
 * @return el número real aleatorio generado si tiene éxito, FALLO si alguno de los argumentos es negativo
 * @example double d = aleatorioEntre2(5.94, 8.32, 4); // d=7.358100;
 */
double aleatorioEntre2(double inf, double sup, int prec)
{
	int infi=(int)inf, supi=((int)sup)+1;
	int r; 
	double decimal;
	int _100tfko;
	double resul, temp;
	if(prec<0 || inf<0 || sup<0) return FALLO;
    if(inf>sup){ inf=sup+inf; sup=inf-sup; inf = inf-sup; }
	temp=inf; inf=0; sup-=temp;
	r = (rand() % (supi-infi+1))+infi;
	_100tfko=pow(10,prec);
	decimal = ((double)(rand()%_100tfko))/(double)_100tfko;
	resul=(double)r + decimal;
	while(resul>sup || resul<inf)
		if(resul < inf) resul+=((sup-inf)/2);
			else if(resul > sup) resul-=((sup-inf)/2);
	return resul+temp;
}

/**
 * Calcula un número entero aleatorio entre 2 enteros dados
 * @param inf (int): número real que será siempre menor o igual que el número generado por la función
 * @param sup (int): número real que será siempre mayor o igual que el número generado por la función
 * @return el número entero aleatorio generado.
 * @example int num = enteroAleatorioConSigno(-4, 4); // [-4, -3, -2, -1, 0, 1, 2, 3 ó 4]
 */
int enteroAleatorioConSigno(int inf, int sup)
{
    int temp = inf;
    int resul=0;
    if(inf>sup){ inf=sup+inf; sup=inf-sup; inf = inf-sup; }
    sup-=inf;
    inf=0;
    resul=rand()%(sup+1);
    return resul+temp;
}

/**
 * Hay que pasarle un puntero a string que esté apuntando a null
 * Deja en el puntero la subcadena de cad que va desde los índices inf a sup.
 * @param cad (string): cadena de caracteres que será recortada por la función.
 * @param inf (int): primer caracter que formará parte de la cadena recortada (empezando en 0)
 * @param sup (int): último caracter que formará parte de la cadena recortada (empezando en 0)
 * @return
 * @example string var = substring("holamundo", 3, 6); // var = "amun"
 */
string substring(string cad, int inf, int sup)
{
    if (cad == NULL || inf < 0 || sup < inf || sup >= (int)strlen(cad)) return NULL;
    int len = sup - inf + 1;
    string result = malloc((len + 1) * sizeof(char));
    if (result == NULL) return NULL;
    for (int i = 0; i < len; i++) {
        result[i] = cad[inf + i];
    }
    result[len] = '\0';
	return result;
}

/**
 * Cuenta el número de veces que aparece el carácter dado en la cadena dada y devuelve el resultado.
 * @param s (string): cadena de caracteres en la que se va a buscarMax
 * @param cc (char): caracter que se va a buscar
 * @return número de veces que 'cc' aparece en 's', o FALLO si 's' es NULL
 * @example int n = numaparicioneschar("holamundo", 'o'); // n=2;
 */
int numaparicioneschar(string s, char cc)
{
	int i=0; char c;
	if(s==NULL) return FALLO;
	c=siguienteChar(s);
	while(c!='\0')
	{
		if(c==cc) i++;
		c=siguienteChar(NULL);
	}
	return i;
}


/**
 * Cuenta el número de veces que aparece una cadena de caracteres en otra cadena dada y devuelve el resultado.
 * @param s (string): cadena de caracteres en la que se va a buscarMax
 * @param ss (string): cadena de caracteres que se va a buscar
 * @return número de veces que 'ss' aparece en 's', o FALLO si alguno de los dos strings es NULL
 * @example int n = numaparicionessub("habersimemuero", "er"); // n=2;
 */
int numaparicionessub(string s, string ss)
{
    if (s == NULL || ss == NULL || strlen(ss) == 0) return 0;
    int count = 0;
    int len_s = strlen(s);
    int len_ss = strlen(ss);
    for (int i = 0; i <= len_s - len_ss; i++) {
        int j = 0;
        while (j < len_ss && s[i + j] == ss[j]) j++;
        if (j == len_ss) count++;
    }
    return count;
}

/** 
 * Va devolviendo el siguiente char de un string respecto a la invocacion anterior.
 * La primera invocacion se debe hacer pasando el string a recorrer. En el resto, NULL.
 * @param cadena (string): cadena a recorrer, será NULL si ya se está realizando un recorrido.
 * @return el siguiente caracter de la cadena, o el primero si no se ha pasado NULL.
 * @example string s = "Hola mundo"; char c; \
 * * c=siguienteChar(s); // c = 'H' \
 * * c=siguienteChar(NULL); // c = 'o' \
 * * c=siguienteChar(NULL); // c = 'l' \
 * * c=siguienteChar(NULL); // c = 'a' \
 * * c=siguienteChar(NULL); // c = ' ' y así sucesivamente
 */
char siguienteChar(string cadena)
{
	static int i=0;
	static char* c=NULL;
	if(cadena!=NULL)
	{
		i=0;
		c=cadena;
	}
	if(c==NULL || strlen(c)<=1) return FALLO;
	return c[i++];
}
/**
 * Función que deja un string entero en mayúsuculas.
 * @param c (string): cadena de caracteres que se pasará a mayúsculas
 * @return string convertido
 * @example string s = "Hola mundo"; s = todoMayusculas(s); // s = "HOLA MUNDO";
 */
string todoMayusculas (string c) 
{
	string copy; char *aux;
	copy = malloc(strlen(c)*sizeof(char)+1);
	strcpy(copy, c);
	aux=copy;
	while (*aux!='\0')
	{
	  	if ((*aux >= 'a' ) && (*aux <= 'z')) *aux -= 32;
	    aux++;
	}
	return copy;
} 
/**
 * Función que deja un string entero en minúsuculas.
 * @param c (string): cadena de caracteres que se pasará a minúsculas
 * @return string convertido
 * @example string s = "Hola mundo"; s = todoMinusculas(s); // s = "hola mundo";
 */
string todoMinusculas (string c) 
{
	string copy; char *aux;
	copy = malloc(strlen(c)*sizeof(char)+1);
	strcpy(copy, c);
	aux=copy;
	while (*aux!='\0')
	{
	  	if ((*aux >= 'A' ) && (*aux <= 'Z')) *aux += 32;
	    aux++;
	}
	return copy;
} 


/**
 * Inicializa los campos de la pila pasada por referencia
 * @param p (Pila ref): variable pila que se va a inicializar
 * @return EXITO si no hay errores, FALLO si la función recibe NULL
 * @example Pila p; pilaCreaVacia(&p);
 */
int pilaCreaVacia(Pila *p)
{
    if(p==NULL) return FALLO;
    *p = NULL;
    return EXITO;
}

/**
 * Comprueba si hay algún elemento metido en la pila
 * @param p (Pila ref): variable pila que se va a examinar
 * @return TRUE si no hay ningún elemento, FALSE en caso contrario
 * @example if(pilaVacia(&p)==TRUE) print(0);
 */
boolean pilaVacia(Pila *pila){return ((*pila)==NULL)?TRUE:FALSE;}

/**
 * Introduce un elemento en la cumbre de la pila
 * @param elemento (tipoElementoP): elemento que se introducirá en la pila
 * @param p (Pila ref): variable pila en la que se introducirá el elemento
 * @return FALLO si 'p' es NULL, EXITO en caso contrario
 * @example pilaInserta(2, &p); pilaInserta(4, &p); // la pila tendrá [4, 2]
 */
int pilaInserta(tipoElementoP elemento, Pila *p)
{
	Pila temp;
	if (p==NULL || NULL == (temp = malloc(sizeof(tipoCeldaP)))) return FALLO;
	temp->elemento = elemento;
	temp->sig = *p;
	*p = temp;
	return EXITO;
}

/**
 * Extrae el elemento en la cumbre de la pila
 * @param p (Pila ref): variable pila de la que se extraerá el elemento
 * @return tipoElementoP: el elemento extraído
 * @example Pila p; pilaCreaVacia(&p); pilaInserta(2, &p); pilaInserta(4, &p); tipoElementoP t = pilaSuprime(&p); // t=4;
 */
tipoElementoP pilaSuprime(Pila *p)
{
	tipoElementoP x;
	Pila temp;
	if (p==NULL||pilaVacia(p)==TRUE) exit(-1);
	x = (*p)->elemento;
	temp=*p;
	(*p) = (*p)->sig;
	free(temp);
	return x;
}

/**
 * Imprime la pila en formato vertical.
 * @param p (Pila): pila que se imprimirá por consola
 * @return void
 * @example Pila p; pilaCreaVacia(&p); pilaInserta(3, &p); pilaInserta(2, &p); pilaInserta(4, &p); pilaImprime(p);
 * Imprimirá: "|4|
 *             |2|
 *             |3|
 *              - 
 *            "
 */
void pilaImprime(Pila p)
{
    tipoElementoP x;
    if(pilaVacia(&p))
    {
        print("\n|_|\n");
        return;
    }
    while(p!=NULL)
    {
        print("|");
        print(p->elemento);
        print("|");
        NUEVA_LINEA;
        p=p->sig;
    }
    print(" -");
    NUEVA_LINEA;
}

/**
 * Inicializa los campos de la cola pasada por referencia
 * @param c (Cola ref): variable cola que se va a inicializar
 * @return EXITO si no hay errores, FALLO si la función recibe NULL
 * @example Cola c; colaCreaVacia(&c);
 */
int colaCreaVacia(Cola *c)
{
	if(NULL==c) return FALLO;
	c->fondo = NULL;
    c->frente = NULL;
 	return EXITO;
}

int colaArbolCreaVacia(ColaArbol *c)
{
	if(NULL==c) return FALLO;
	c->fondo = NULL;
    c->frente = NULL;
 	return EXITO;
}

/**
 * Comprueba si hay algún elemento metido en la cola
 * @param c (Cola ref): variable cola que se va a examinar
 * @return TRUE si no hay ningún elemento, FALSE en caso contrario
 * @example if(colaVacia(&c)==TRUE) print(0);
 */
boolean colaVacia(Cola *c){return ((c->frente==NULL) && (c->fondo==NULL))?TRUE:FALSE;}
boolean colaArbolVacia(ColaArbol *c){return ((c->frente==NULL) && (c->fondo==NULL))?TRUE:FALSE;}

/**
 * Introduce un elemento al final de la cola
 * @param elemento (tipoElementoC): elemento que se introducirá en la cola
 * @param c (Cola ref): variable cola en la que se introducirá el elemento
 * @return FALLO si 'c' es NULL, EXITO en caso contrario
 * @example colaInserta(2, &c); colaInserta(4, &c); // la cola tendrá [2, 4]
 */
int colaInserta(tipoElementoC elemento, Cola *c)
{
	tipoCeldaC *nuevo;
    if (c==NULL || NULL==(nuevo=malloc(sizeof(tipoCeldaC)))) return FALLO;
	nuevo->elemento = elemento;
	nuevo->sig = NULL;
	if(colaVacia(c))
	{
		c->frente = nuevo;
		c->fondo = nuevo;
	}else
	{
		c->fondo->sig = nuevo;
		c->fondo = nuevo;
	}
	return EXITO;    
}

int colaArbolInserta(tipoElementoCDA elemento, ColaArbol *c)
{
	tipoCeldaCDA *nuevo;
    if (c==NULL || NULL==(nuevo=malloc(sizeof(tipoCeldaCDA)))) return FALLO;
	nuevo->elemento = elemento;
	nuevo->sig = NULL;
	if(colaArbolVacia(c))
	{
		c->frente = nuevo;
		c->fondo = nuevo;
	}else
	{
		c->fondo->sig = nuevo;
		c->fondo = nuevo;
	}
	return EXITO;    
}

/**
 * Extrae el elemento al principio de la cola
 * @param c (Cola ref): variable pila de la que se extraerá el elemento
 * @return tipoElementoP: el elemento extraído
 * @example Cola c; colaCreaVacia(&c); colaInserta(2, &c); colaInserta(4, &c); tipoElementoC t = colaSuprime(&c); // t=2;
 */
tipoElementoC colaSuprime(Cola *c)
{
	tipoElementoC x;
    tipoCeldaC *aBorrar;
	if(colaVacia(c)==TRUE) exit(-1);
	x = c->frente->elemento;
	if(c->frente == c->fondo)
	{
		aBorrar = c->frente;
		c->frente = NULL;
		c->fondo = NULL;
		free(aBorrar);
	}else
	{
		aBorrar = c->frente;
		c->frente = c->frente->sig;
		free(aBorrar);
	}
	return x;
}

tipoElementoCDA colaArbolSuprime(ColaArbol *c)
{
	tipoElementoCDA x;
    tipoCeldaCDA *aBorrar;
	if(colaArbolVacia(c)==TRUE) exit(-1);
	x = c->frente->elemento;
	if(c->frente == c->fondo)
	{
		aBorrar = c->frente;
		c->frente = NULL;
		c->fondo = NULL;
		free(aBorrar);
	}else
	{
		aBorrar = c->frente;
		c->frente = c->frente->sig;
		free(aBorrar);
	}
	return x;
}

/**
 * Imprime la cola en formato horizontal de izquierda a derecha.
 * @param c (Cola): cola que se imprimirá por consola
 * @return void
 * @example Cola c; colaCreaVacia(&c); colaInserta(3, &c); colaInserta(2, &c); colaInserta(4, &c); tipoElementoC t = colaImprime(c); //imprime "[3, 2, 4]"
 */
void colaImprime(Cola c)
{
    tipoElementoC x;
    print("[");
    while(c.frente!=NULL)
    {
        print(c.frente->elemento);
        if(c.frente->sig!=NULL) print(", ");
        c.frente=c.frente->sig;
    }
    print("]");
    NUEVA_LINEA;
}

/**
 * Añade un carácter al final de la cadena dada
 * @param a (string ref): cadena a la que se añadirá el carácter
 * @param b (char): caracter que se añadirá a la cadena
 * @return FALLO si se pasa NULL como 'a', o si 'a' apunta a NULL, EXITO en caso contrario
 * @example string s = "asdf"; meterLetraEnCadena(s, "g"); // s = "asdfg";
 */
int meterLetraEnCadena(string *a, char b)
{
	string aux=NULL;
	int tam;
	if(a==NULL||*a==NULL) return FALLO;
	if(!strcmp(*a,"")){**a=b; return EXITO;}
	tam=strlen(*a);
	aux=malloc(sizeof(char)*(tam+1));
	strcpy(aux,*a);
	aux[tam]=b;
	aux[tam+1]='\0';
	*a=aux;
	return EXITO;
}

/**
 * Lee una matriz de enteros de tamaño dado por teclado
 * @param f (int): número de filas de la matriz
 * @param c (int): número de columnas de la matriz
 * @param s (string): cadena que se imprimirá por pantalla para pedir la matriz
 * @return la matriz obtenida
 * @example matriz mat = leerMatrizI(4, 2, "Introduce la matriz de 4 filas y 2 columnas: ");
 */
matriz leerMatrizI(int f, int c, string s)
{
	matriz mat; int i, j;

	if (NULL == (mat = malloc(f * sizeof(vector )))) return NULL;
	for (i = 0; i < f; i++) if (NULL == (mat[i] = malloc(c * sizeof(int)))) return NULL;

    println(s);
	if(f==1)
	{
		printf("Introduce la fila:\n");
		for (j = 0; j < c; j++) mat[0][j] = leer(mat[0][j], "");
		return mat;
	}
	for (i = 0; i < f; i++)
	{
		if (i) printf("Siguiente fila:\n");
		else printf("Primera fila:\n");
		for (j = 0; j < c; j++) mat[i][j] = leer(mat[i][j], "");
	}
	return mat;
}
/**
 * Lee una matriz objeto de enteros de tamaño dado por teclado
 * @param f (int): número de filas de la matriz
 * @param c (int): número de columnas de la matriz
 * @param s (string): cadena que se imprimirá por pantalla para pedir la matriz
 * @return la matriz objeto obtenida
 * @example tipoMatriz mat = leerMatrizI_O(4, 2, "Introduce la matriz de 4 filas y 2 columnas: ");
 */
tipoMatriz leerMatrizI_O(int f, int c, string s)
{
	int i, j;
	matriz mat; 
	tipoMatriz tMat;

	if (NULL == (mat = malloc(f * sizeof(vector )))) {
        tMat.matrix = NULL;
        tMat.filas = f;
        tMat.columnas = c;
        return tMat;
    }
    for (i = 0; i < f; i++) {
        if (NULL == (mat[i] = malloc(c * sizeof(int)))) {
            tMat.matrix = NULL;
            tMat.filas = f;
            tMat.columnas = c;
            return tMat;
        }
    }
    tMat.matrix = mat;
    tMat.filas = f;
    tMat.columnas = c;
	return tMat;
}

/**
 * Lee una matriz de reales de tamaño dado por teclado
 * @param f (int): número de filas de la matriz
 * @param c (int): número de columnas de la matriz
 * @param s (string): cadena que se imprimirá por pantalla para pedir la matriz
 * @return la matriz obtenida
 * @example matrizf mat = leerMatrizF(4, 2, "Introduce la matriz de 4 filas y 2 columnas: ");
 */
matrizf leerMatrizF(int f, int c, string s)
{
	matrizf mat; int i, j;

	if (NULL == (mat = malloc(f * sizeof(vectorf)))) return NULL;
	for (i = 0; i < f; i++) if (NULL == (mat[i] = malloc(c * sizeof(float)))) return NULL;

	println(s);
	if(f==1)
	{
		printf("Introduce la fila:\n");
		for (j = 0; j < c; j++) mat[0][j] = leer(mat[0][j], "");
		return mat;
	}
	for (i = 0; i < f; i++)
	{
		if (i) printf("Siguiente fila:\n");
		else printf("Primera fila:\n");
		for (j = 0; j < c; j++) mat[i][j] = leer(mat[i][j], "");
	}
	return mat;
}

/**
 * Lee una matriz objeto de reales de tamaño dado por teclado
 * @param f (int): número de filas de la matriz
 * @param c (int): número de columnas de la matriz
 * @param s (string): cadena que se imprimirá por pantalla para pedir la matriz
 * @return la matriz objeto obtenida
 * @example tipoMatrizf mat = leerMatrizF_O(4, 2, "Introduce la matriz de 4 filas y 2 columnas: ");
 */
tipoMatrizf leerMatrizF_O(int f, int c, string s)
{
	matrizf mat; int i, j;
	tipoMatrizf tMat;
	
	if (NULL == (mat = malloc(f * sizeof(vectorf)))) {
        tMat.matrix = NULL;
        tMat.filas = f;
        tMat.columnas = c;
        return tMat;
    }
    for (i = 0; i < f; i++) {
        if (NULL == (mat[i] = malloc(c * sizeof(float)))) {
            tMat.matrix = NULL;
            tMat.filas = f;
            tMat.columnas = c;
            return tMat;
        }
    }
    tMat.matrix = mat;
    tMat.filas = f;
    tMat.columnas = c;
	return tMat;
}

/**
 * Calcula una matriz de enteros aleatorios de tamaño dado
 * @param f (int): número de filas de la matriz
 * @param c (int): número de columnas de la matriz
 * @param a (int): límite inferior de los números que contendrá la matriz
 * @param b (int): límite superior de los números que contendrá la matriz
 * @return la matriz generada
 * @example matriz mat = generarMatrizI(4, 2, -9, 9); //matriz de 4 filas y 2 columnas con números de una cifra positivos y negativos
 */
matriz generarMatrizI(int f, int c, int a, int b)
{
	matriz mat; int i, j;
	if (NULL == (mat = malloc(f * sizeof(vector )))) return NULL;
	for (i = 0; i < f; i++) if (NULL == (mat[i] = malloc(c * sizeof(int)))) return NULL;
	if(a>b) { a=a+b; b=a-b; a=a-b; }
	srand(time(NULL));
	for(i=0; i<f; i++)
	    for(j=0; j<c; j++)
	        mat[i][j]=enteroAleatorioConSigno(a,b);
	return mat;
}
/**
 * Calcula una matriz objeto de enteros aleatorios de tamaño dado
 * @param f (int): número de filas de la matriz
 * @param c (int): número de columnas de la matriz
 * @param a (int): límite inferior de los números que contendrá la matriz
 * @param b (int): límite superior de los números que contendrá la matriz
 * @return la matriz objeto generada
 * @example tipoMatriz mat = generarMatrizI_O(4, 2, -9, 9); //matriz de 4 filas y 2 columnas con números de una cifra positivos y negativos
 */
tipoMatriz generarMatrizI_O(int f, int c, int a, int b)
{
	tipoMatriz tMat;
	tMat.filas=f;
	tMat.columnas=c;
	tMat.matrix=generarMatrizI(f,c,a,b);
	return tMat;
}

/**
 * Calcula una matriz de enteros aleatorios de tamaño dado
 * @param f (int): número de filas de la matriz
 * @param c (int): número de columnas de la matriz
 * @param a (float): límite inferior de los números que contendrá la matriz
 * @param b (float): límite superior de los números que contendrá la matriz
 * @param p (int): número de decimales de precisión de los números de la matriz ('2' serán centésimas, '3' serán milésimas, etc)
 * @return la matriz generada
 * @example matrizf mat = generarMatrizF(4, 2, -9.99, 9.99, 2); //matriz de 4 filas y 2 columnas con números reales de una cifra entera y 2 decimales
 */
matrizf generarMatrizF(int f, int c, float a, float b, int p)
{
	matrizf mat; int i, j;
	if (NULL == (mat = malloc(f * sizeof(vectorf )))) return NULL;
	for (i = 0; i < f; i++) if (NULL == (mat[i] = malloc(c * sizeof(float)))) return NULL;
	if(a>b) { a=a+b; b=a-b; a=a-b; }
    srand(time(NULL));
	for(i=0; i<f; i++)
	    for(j=0; j<c; j++)
	        mat[i][j]=aleatorioEntre2((double) a, (double) b, p);
	return mat;
}

/**
 * Calcula una matriz objeto de enteros aleatorios de tamaño dado
 * @param f (int): número de filas de la matriz
 * @param c (int): número de columnas de la matriz
 * @param a (float): límite inferior de los números que contendrá la matriz
 * @param b (float): límite superior de los números que contendrá la matriz
 * @param p (int): número de decimales de precisión de los números de la matriz ('2' serán centésimas, '3' serán milésimas, etc)
 * @return la matriz objeto generada
 * @example tipoMatrizf mat = generarMatrizF_O(4, 2, -9.99, 9.99, 2); //matriz de 4 filas y 2 columnas con números reales de una cifra entera y 2 decimales
 */
tipoMatrizf generarMatrizF_O(int f, int c, int a, int b, int p)
{
	tipoMatrizf tMat;
	tMat.filas=f;
	tMat.columnas=c;
	tMat.matrix=generarMatrizF(f,c,a,b,p);
	return tMat;
}

/**
 * Imprime por consola la matriz de enteros dada
 * @param mat (matriz): matriz a imprimir
 * @param f (int): número de filas de la matriz
 * @param c (int): número de columnas de la matriz
 * @return void
 */
void imprimirMatrizI(matriz  mat, int f, int c)
{
	int i, j;

	if (mat == NULL) return;
	for (i = 0; i < f; i++) if (mat[i]==NULL) return;

	for (i = 0; i < f; i++)
	{
		for (j = 0; j < c; j++) printf("%d\t", mat[i][j]);
		NUEVA_LINEA;
	}
}

/**
 * Imprime por consola la matriz objeto de enteros dada
 * @param mat (tipoMatriz): matriz a imprimir
 * @return void
 */
void imprimirMatrizI_O(tipoMatriz  mat)
{
	imprimirMatrizI(mat.matrix, mat.filas, mat.columnas);
}

/**
 * Imprime por consola la matriz de reales dada
 * @param mat (matrizf): matriz a imprimir
 * @param f (fl): número de filas de la matriz
 * @param c (int): número de columnas de la matriz
 * @return void
 */
void imprimirMatrizF(matrizf mat, int f, int c)
{
	int i, j;

	if (mat == NULL) return;
	for (i = 0; i < f; i++) if (mat[i] == NULL) return;

	for (i = 0; i < f; i++)
	{
		for (j = 0; j < c; j++) printf("%f\t", mat[i][j]);
		NUEVA_LINEA;
	}
}

/**
 * Imprime por consola la matriz objeto de reales dada
 * @param mat (tipoMatrizf): matriz a imprimir
 * @return void
 */
void imprimirMatrizF_O(tipoMatrizf mat)
{
	imprimirMatrizF(mat.matrix, mat.filas, mat.columnas);
}

/**
 * Calcula el producto matricial de dos matrices de enteros dadas
 * @param ma (matriz): matriz que servirá de primer operando
 * @param mb (matriz): matriz que servirá de segundo operando
 * @param a (int): número de filas del primer operando
 * @param bc (int): número de columnas del primer operando y filas del segundo
 * @param d (int): número de columnas del segundo operando
 * @return NULL si alguna de las matrices vale NULL, y la matriz producto final en caso contrario
 * @example matriz m = multiplicarMatrI(ma, mb, 3, 4, 5); // m = resultado de multiplicar una matriz 3x4 por una 4x5
 */
matriz  multiplicarMatrI(matriz  ma, matriz  mb, int a, int bc, int d)
{
	matriz  result; int i, j, k, suma;

	if (ma == NULL) return NULL;
	for (i = 0; i < a; i++) if (ma[i] == NULL) return NULL;

	if (mb == NULL) return NULL;
	for (i = 0; i < bc; i++) if (mb[i] == NULL) return NULL;

	if (NULL == (result = malloc(a * sizeof(vector )))) return NULL;
	for (i = 0; i < a; i++) if (NULL == (result[i] = malloc(d * sizeof(int)))) return NULL;

	for (i = 0; i < d; i++)
	{
		for (int j = 0; j < a; j++)
		{
			suma = 0;
			for (int k = 0; k < bc; k++)
				suma += ma[j][k] * mb[k][i];
			result[j][i] = suma;
		}
	}
	return result;
}

/**
 * Calcula el producto matricial de dos matrices objeto de enteros dadas
 * @param ma (tipoMatriz): matriz que servirá de primer operando
 * @param mb (tipoMatriz): matriz que servirá de segundo operando
 * @return la primera matriz si ocurre algún fallo durante la operación o si los operandos no son compatibles, y la matriz producto final en caso contrario
 * @example tipoMatriz m = multiplicarMatrI_O(ma, mb); // m = resultado de multiplicar ma por mb
 */
tipoMatriz multiplicarMatrI_O(tipoMatriz ma, tipoMatriz mb)
{
	tipoMatriz tMat;
	if(ma.columnas!=mb.filas) return ma;
	tMat.filas=ma.filas;
	tMat.columnas=mb.columnas;
	tMat.matrix= multiplicarMatrI(ma.matrix, mb.matrix, ma.filas, ma.columnas, mb.columnas);	
	if(tMat.matrix==NULL) return ma;
	return tMat;
}

/**
 * Calcula el producto matricial de dos matrices de reales dadas
 * @param ma (matrizf): matriz que servirá de primer operando
 * @param mb (matrizf): matriz que servirá de segundo operando
 * @param a (int): número de filas del primer operando
 * @param bc (int): número de columnas del primer operando y filas del segundo
 * @param d (int): número de columnas del segundo operando
 * @return NULL si alguna de las matrices vale NULL, y la matriz producto final en caso contrario
 * @example matrizf m = multiplicarMatrF(ma, mb, 3, 4, 5); // m = resultado de multiplicar una matriz 3x4 por una 4x5
 */
matrizf multiplicarMatrF(matrizf ma, matrizf mb, int a, int bc, int d)
{
	matrizf result; int i, j, k; float suma;

	if (ma == NULL) return NULL;
	for (i = 0; i < a; i++) if (ma[i] == NULL) return NULL;

	if (mb == NULL) return NULL;
	for (i = 0; i < bc; i++) if (mb[i] == NULL) return NULL;

	if (NULL == (result = malloc(a * sizeof(vectorf)))) return NULL;
	for (i = 0; i < a; i++) if (NULL == (result[i] = malloc(d * sizeof(float)))) return NULL;

	for (i = 0; i < d; i++)
	{
		for (int j = 0; j < a; j++)
		{
			suma = 0;
			for (int k = 0; k < bc; k++)
				suma += ma[j][k] * mb[k][i];
			result[j][i] = suma;
		}
	}
	return result;
}

/**
 * Calcula el producto matricial de dos matrices objeto de reales dadas
 * @param ma (tipoMatrizf): matriz que servirá de primer operando
 * @param mb (tipoMatrizf): matriz que servirá de segundo operando
 * @return la primera matriz si ocurre algún fallo durante la operación o si los operandos no son compatibles, y la matriz producto final en caso contrario
 * @example tipoMatrizf m = multiplicarMatrF_O(ma, mb); // m = resultado de multiplicar ma por mb
 */
tipoMatrizf multiplicarMatrF_O(tipoMatrizf ma, tipoMatrizf mb)
{
	tipoMatrizf tMat;
	if(ma.columnas!=mb.filas) return ma;
	tMat.filas=ma.filas;
	tMat.columnas=mb.columnas;
	tMat.matrix = multiplicarMatrF(ma.matrix, mb.matrix, ma.filas, ma.columnas, mb.columnas);	
	if(tMat.matrix==NULL) return ma;
	return tMat;
}

/**
 * Calcula la suma matricial de dos matrices de enteros dadas
 * @param ma (matriz): matriz que servirá de primer operando
 * @param mb (matriz): matriz que servirá de segundo operando
 * @param f (int): número de filas de los operandos
 * @param c (int): número de columnas de los operandos
 * @return NULL si alguna de las matrices vale NULL, y la matriz suma final en caso contrario
 * @example matriz m = sumarMatrI(ma, mb, 3, 2); // m = resultado de sumar dos matrices 3x2
 */
matriz  sumarMatrI(matriz  ma, matriz  mb, int f, int c)
{
	matriz  result; int i, j;

	if (ma == NULL) return NULL;
	for (i = 0; i < f; i++) if (ma[i] == NULL) return NULL;

	if (mb == NULL) return NULL;
	for (i = 0; i < f; i++) if (mb[i] == NULL) return NULL;

	if (NULL == (result = malloc(f * sizeof(vector )))) return NULL;
	for (i = 0; i < f; i++) if (NULL == (result[i] = malloc(c * sizeof(int)))) return NULL;

	for (i = 0; i < f; i++)
		for (int j = 0; j < c; j++)
			result[i][j] = ma[i][j] + mb[i][j];
	return result;
}

/**
 * Calcula la suma matricial de dos matrices objeto de enteros dadas
 * @param ma (tipoMatriz): matriz que servirá de primer operando
 * @param mb (tipoMatriz): matriz que servirá de segundo operando
 * @return la primera matriz si ocurre algún fallo durante la operación o si los operandos no son compatibles, y la matriz suma final en caso contrario
 * @example tipoMatriz m = sumarMatrI_O(ma, mb); // m = resultado de sumar mb a ma
 */
tipoMatriz sumarMatrI_O(tipoMatriz ma, tipoMatriz mb)
{
	tipoMatriz tMat;
	if(ma.columnas!=mb.columnas) return ma;
	if(ma.filas!=mb.filas) return ma;
	tMat.filas=ma.filas;
	tMat.columnas=ma.columnas;
    tMat.matrix=sumarMatrI(ma.matrix, mb.matrix, ma.filas, ma.columnas);
	if(tMat.matrix==NULL) return ma;
	return tMat;
}

/**
 * Calcula la suma matricial de dos matrices de reales dadas
 * @param ma (matrizf): matriz que servirá de primer operando
 * @param mb (matrizf): matriz que servirá de segundo operando
 * @param f (int): número de filas de los operandos
 * @param c (int): número de columnas de los operandos
 * @return NULL si alguna de las matrices vale NULL, y la matriz suma final en caso contrario
 * @example matrizf m = sumarMatrF(ma, mb, 3, 2); // m = resultado de sumar dos matrices 3x2
 */
matrizf sumarMatrF(matrizf ma, matrizf mb, int f, int c)
{
	matrizf result; int i, j;

	if (ma == NULL) return NULL;
	for (i = 0; i < f; i++) if (ma[i] == NULL) return NULL;

	if (mb == NULL) return NULL;
	for (i = 0; i < f; i++) if (mb[i] == NULL) return NULL;

	if (NULL == (result = malloc(f * sizeof(vectorf)))) return NULL;
	for (i = 0; i < f; i++) if (NULL == (result[i] = malloc(c * sizeof(float)))) return NULL;

	for (i = 0; i < f; i++)
		for (int j = 0; j < c; j++)
			result[i][j] = ma[i][j] + mb[i][j];
	return result;
}

/**
 * Calcula la suma matricial de dos matrices objeto de reales dadas
 * @param ma (tipoMatrizf): matriz que servirá de primer operando
 * @param mb (tipoMatrizf): matriz que servirá de segundo operando
 * @return la primera matriz si ocurre algún fallo durante la operación o si los operandos no son compatibles, y la matriz suma final en caso contrario
 * @example tipoMatrizf m = sumarMatrF_O(ma, mb); // m = resultado de sumar mb a ma
 */
tipoMatrizf sumarMatrF_O(tipoMatrizf ma, tipoMatrizf mb)
{
	tipoMatrizf tMat;
	if(ma.columnas!=mb.columnas) return ma;
	if(ma.filas!=mb.filas) return ma;
	tMat.filas=ma.filas;
	tMat.columnas=ma.columnas;
    tMat.matrix=sumarMatrF(ma.matrix, mb.matrix, ma.filas, ma.columnas);
	if(tMat.matrix==NULL) return ma;
	return tMat;
}

/**
 * Calcula la resta matricial de dos matrices de enteros dadas
 * @param ma (matriz): matriz que servirá de minuendo
 * @param mb (matriz): matriz que servirá de sustraendo
 * @param f (int): número de filas de los operandos
 * @param c (int): número de columnas de los operandos
 * @return NULL si alguna de las matrices vale NULL, y la matriz diferencia en caso contrario
 * @example matriz m = restarMatrI(ma, mb, 3, 2); // m = resultado de restar dos matrices 3x2
 */
matriz  restarMatrI(matriz  ma, matriz  mb, int f, int c)
{
	matriz  result; int i, j;

	if (ma == NULL) return NULL;
	for (i = 0; i < f; i++) if (ma[i] == NULL) return NULL;

	if (mb == NULL) return NULL;
	for (i = 0; i < f; i++) if (mb[i] == NULL) return NULL;

	if (NULL == (result = malloc(f * sizeof(vector )))) return NULL;
	for (i = 0; i < f; i++) if (NULL == (result[i] = malloc(c * sizeof(int)))) return NULL;

	for (i = 0; i < f; i++)
		for (int j = 0; j < c; j++)
			result[i][j] = ma[i][j] - mb[i][j];
	return result;
}

/**
 * Calcula la resta matricial de dos matrices objeto de enteros dadas
 * @param ma (tipoMatriz): matriz que servirá de minuendo
 * @param mb (tipoMatriz): matriz que servirá de sustraendo
 * @return la primera matriz si ocurre algún fallo durante la operación o si los operandos no son compatibles, y la matriz diferencia en caso contrario
 * @example tipoMatriz m = restarMatrI_O(ma, mb); // m = resultado de restar mb a ma
 */
tipoMatriz restarMatrI_O(tipoMatriz ma, tipoMatriz mb)
{
	tipoMatriz tMat;
	if(ma.columnas!=mb.columnas) return ma;
	if(ma.filas!=mb.filas) return ma;
	tMat.filas=ma.filas;
	tMat.columnas=ma.columnas;
    tMat.matrix=restarMatrI(ma.matrix, mb.matrix, ma.filas, ma.columnas);
	if(tMat.matrix==NULL) return ma;
	return tMat;
}

/**
 * Calcula la resta matricial de dos matrices de reales dadas
 * @param ma (matrizf): matriz que servirá de minuendo
 * @param mb (matrizf): matriz que servirá de sustraendo
 * @param f (int): número de filas de los operandos
 * @param c (int): número de columnas de los operandos
 * @return NULL si alguna de las matrices vale NULL, y la matriz diferencia en caso contrario
 * @example matrizf m = restarMatrF(ma, mb, 3, 2); // m = resultado de restar dos matrices 3x2
 */
matrizf restarMatrF(matrizf ma, matrizf mb, int f, int c)
{
	matrizf result; int i, j;

	if (ma == NULL) return NULL;
	for (i = 0; i < f; i++) if (ma[i] == NULL) return NULL;

	if (mb == NULL) return NULL;
	for (i = 0; i < f; i++) if (mb[i] == NULL) return NULL;

	if (NULL == (result = malloc(f * sizeof(vectorf)))) return NULL;
	for (i = 0; i < f; i++) if (NULL == (result[i] = malloc(c * sizeof(float)))) return NULL;

	for (i = 0; i < f; i++)
		for (int j = 0; j < c; j++)
			result[i][j] = ma[i][j] - mb[i][j];
	return result;
}

/**
 * Calcula la resta matricial de dos matrices objeto de reales dadas
 * @param ma (tipoMatrizf): matriz que servirá de minuendo
 * @param mb (tipoMatrizf): matriz que servirá de sustraendo
 * @return la primera matriz si ocurre algún fallo durante la operación o si los operandos no son compatibles, y la matriz diferencia en caso contrario
 * @example tipoMatrizf m = restarMatrF_O(ma, mb); // m = resultado de restar mb a ma
 */
tipoMatrizf restarMatrF_O(tipoMatrizf ma, tipoMatrizf mb)
{
	tipoMatrizf tMat;
	if(ma.columnas!=mb.columnas) return ma;
	if(ma.filas!=mb.filas) return ma;
	tMat.filas=ma.filas;
	tMat.columnas=ma.columnas;
    tMat.matrix=restarMatrF(ma.matrix, mb.matrix, ma.filas, ma.columnas);
	if(tMat.matrix==NULL) return ma;
	return tMat;
}

/**
 * Calcula el producto de una matriz dada por un producto escalar dado
 * @param a (int): escalar que se multiplicará a la matriz
 * @param mat (matriz): matriz a la que se multiplicará el escalar
 * @param f (int): número de filas de la matriz
 * @param c (int): número de columnas de la matriz
 * @return NULL si se pasa NULL como matriz, y el resultado final en caso contrario
 * @example matriz m = numPorMatrI(4, m, 3, 2); // multiplica la matriz 3x2 'm' por 4
 */
matriz numPorMatrI(int a, matriz mat, int f, int c)
{
	int i,j; matriz m;
	if (mat == NULL) return NULL;
	for (i = 0; i < f; i++) if (mat[i] == NULL) return NULL;
	if(NULL==(m=malloc(f*sizeof(vector)))) return NULL;
	for(i=0; i<f;i++) if(NULL==(m[i]=malloc(c*sizeof(int)))) return NULL;
	for(i=0; i<f; i++)
		for(j=0;j<c;j++)
			m[i][j]=mat[i][j]*a;
	return m;
}

/**
 * Calcula el producto de una matriz objeto dada por un producto escalar dado
 * @param a (int): escalar que se multiplicará a la matriz
 * @param mat (tipoMatriz): matriz objeto a la que se multiplicará el escalar
 * @return la matriz original si ocurre algún fallo durante la operación, y la matriz resutlado en caso contrario
 * @example tipoMatriz m = numPorMatrI_O(4, m,); // multiplica la matriz 'm' por 4
 */
tipoMatriz numPorMatrI_O(int a, tipoMatriz mat)
{
	tipoMatriz tMat;
	tMat.filas=mat.filas;
	tMat.columnas=mat.columnas;
	tMat.matrix=numPorMatrI(a,mat.matrix,mat.filas,mat.columnas);
	if(tMat.matrix==NULL) return mat;
	return tMat;
}

/**
 * Calcula el producto de una matriz de reales dada por un producto escalar dado
 * @param a (float): escalar que se multiplicará a la matriz
 * @param mat (matrizf): matriz a la que se multiplicará el escalar
 * @param f (int): número de filas de la matriz
 * @param c (int): número de columnas de la matriz
 * @return NULL si se pasa NULL como matriz, y el resultado final en caso contrario
 * @example matrizf m = numPorMatrF(4.0, m, 3, 2); // multiplica la matriz 3x2 'm' por 4
 */
matrizf numPorMatrF(float a, matrizf mat, int f, int c)
{
	int i,j; matrizf m;
	if (mat == NULL) return NULL;
	for (i = 0; i < f; i++) if (mat[i] == NULL) return NULL;
	if(NULL==(m=malloc(f*sizeof(vectorf)))) return NULL;
	for(i=0; i<f;i++) if(NULL==(m[i]=malloc(c*sizeof(float)))) return NULL;
	for(i=0; i<f; i++)
		for(j=0;j<c;j++)
			m[i][j]=mat[i][j]*a;
	return m;
}

/**
 * Calcula el producto de una matriz objeto de reales dada por un producto escalar dado
 * @param a (int): escalar que se multiplicará a la matriz
 * @param mat (tipoMatrizf): matriz objeto a la que se multiplicará el escalar
 * @return la matriz original si ocurre algún fallo durante la operación, y la matriz resutlado en caso contrario
 * @example tipoMatrizf m = numPorMatrF_O(4.0, m,); // multiplica la matriz 'm' por 4
 */
tipoMatrizf numPorMatrF_O(int a, tipoMatrizf mat)
{
	tipoMatrizf tMat;
	tMat.filas=mat.filas;
	tMat.columnas=mat.columnas;
	tMat.matrix=numPorMatrF(a,mat.matrix,mat.filas,mat.columnas);
	if(tMat.matrix==NULL) return mat;
	return tMat;
}

/**
 * Superpone dos matrices de enteros de forma que se obtiene una matriz final igual de alta y el doble de ancha
 * @param ma (matriz): matriz que quedará encima en la superposición
 * @param mb (matriz): matriz que quedará debajo en la superposición
 * @param ac (int): número de filas de ambas matrices
 * @param b (int): número de columnas de la primera matriz
 * @param d (int): número de columnas de la segunda matriz
 * @return NULL si se recibe NULL en alguno de los operandos, y la matriz [ma|mb] en caso contrario
 * @example matriz m = concatenarMatricesEnHorizontalI(ma, mb, 3, 6, 2) // m = matriz 3x6 concatenada horizontalmente con una matriz 3x2, quedará una 3x8
 */
matriz  concatenarMatricesEnHorizontalI(matriz  ma, matriz  mb, int ac, int b, int d)
{
	matriz  result; int i, j;

	if (ma == NULL) return NULL;
	for (i = 0; i < ac; i++) if (ma[i] == NULL) return NULL;

	if (mb == NULL) return NULL;
	for (i = 0; i < ac; i++) if (mb[i] == NULL) return NULL;

	if (NULL == (result = malloc(ac * sizeof(vector )))) return NULL;
	for (i = 0; i < ac; i++) if (NULL == (result[i] = malloc((b + d) * sizeof(int)))) return NULL;
	for (i = 0; i < ac; i++)
		for (j = 0; j < b; j++)
			result[i][j] = ma[i][j];
	for (i = 0; i < ac; i++)
		for (j = 0; j < d; j++)
			result[i][j + b] = mb[i][j];
	return result;
}

/**
 * Superpone dos matrices objeto de enteros de forma que se obtiene una matriz final igual de alta y el doble de ancha
 * @param ma (tipoMatriz): matriz objeto que quedará encima en la superposición
 * @param mb (tipoMatriz): matriz objeto que quedará debajo en la superposición
 * @return la primera matriz si se recibe NULL en alguno de los operandos o si las matrices no son compatibles, y la matriz [ma|mb] en caso contrario
 * @example tipoMatriz m = concatenarMatricesEnHorizontalI_O(ma, mb) // m = matrices ma y mb concatenadas horizontalmente
 */
tipoMatriz concatenarMatricesEnHorizontalI_O(tipoMatriz ma, tipoMatriz mb)
{
	tipoMatriz tMat;
	if(ma.filas!=mb.filas) return ma;
	tMat.filas=ma.filas;
	tMat.columnas=ma.columnas+mb.columnas;
	tMat.matrix=concatenarMatricesEnHorizontalI(ma.matrix, mb.matrix, ma.filas, ma.columnas, mb.columnas);
	if(tMat.matrix==NULL) return ma;
	return tMat;
}

/**
 * Superpone dos matrices de reales de forma que se obtiene una matriz final igual de alta y el doble de ancha
 * @param ma (matrizf): matriz que quedará encima en la superposición
 * @param mb (matrifz): matriz que quedará debajo en la superposición
 * @param ac (int): número de filas de ambas matrices
 * @param b (int): número de columnas de la primera matriz
 * @param d (int): número de columnas de la segunda matriz
 * @return NULL si se recibe NULL en alguno de los operandos, y la matriz [ma|mb] en caso contrario
 * @example matrizf m = concatenarMatricesEnHorizontalF(ma, mb, 3, 6, 2) // m = matriz 3x6 concatenada horizontalmente con una matriz 3x2, quedará una 3x8
 */
matrizf concatenarMatricesEnHorizontalF(matrizf ma, matrizf mb, int ac, int b, int d)
{
	matrizf result; int i, j;

	if (ma == NULL) return NULL;
	for (i = 0; i < ac; i++) if (ma[i] == NULL) return NULL;

	if (mb == NULL) return NULL;
	for (i = 0; i < ac; i++) if (mb[i] == NULL) return NULL;

	if (NULL == (result = malloc(ac * sizeof(vectorf)))) return NULL;
	for (i = 0; i < ac; i++) if (NULL == (result[i] = malloc((b + d) * sizeof(float)))) return NULL;
	for (i = 0; i < ac; i++)
		for (j = 0; j < b; j++)
			result[i][j] = ma[i][j];
	for (i = 0; i < ac; i++)
		for (j = 0; j < d; j++)
			result[i][j + b] = mb[i][j];
	return result;
}

/**
 * Superpone dos matrices objeto de enteros de forma que se obtiene una matriz final igual de alta y el doble de ancha
 * @param ma (tipoMatrizf): matriz objeto que quedará encima en la superposición
 * @param mb (tipoMatrizf): matriz objeto que quedará debajo en la superposición
 * @return la primera matriz si se recibe NULL en alguno de los operandos o si las matrices no son compatibles, y la matriz [ma|mb] en caso contrario
 * @example tipoMatrizf m = concatenarMatricesEnHorizontalF_O(ma, mb) // m = matrices ma y mb concatenadas horizontalmente
 */
tipoMatrizf concatenarMatricesEnHorizontalF_O(tipoMatrizf ma, tipoMatrizf mb)
{
	tipoMatrizf tMat;
	if(ma.filas!=mb.filas) return ma;
	tMat.filas=ma.filas;
	tMat.columnas=ma.columnas+mb.columnas;
	tMat.matrix=concatenarMatricesEnHorizontalF(ma.matrix, mb.matrix, ma.filas, ma.columnas, mb.columnas);
	if(tMat.matrix==NULL) return ma;
	return tMat;
}

/**
 * Superpone dos matrices objeto de enteros de forma que se obtiene una matriz final igual de ancha y el doble de alta
 * @param ma (matriz): matriz objeto que quedará a la izquierda en la superposición
 * @param mb (matriz): matriz objeto que quedará a la derecha en la superposición
 * @param a (int): número de filas de la primera matriz
 * @param c (int): número de filas de la segunda matriz
 * @param bd (int): número de columnas de ambas matrices
 * @return NULL si se recibe NULL en alguno de los operandos o si las matrices no son compatibles, y la matriz \
 * [ma] \
 * [--] \
 * [mb] en caso contrario.
 * @example matriz m = concatenarMatricesEnVerticalI(ma, mb, 3, 6, 2) // m = matriz 3x2 concatenada verticalmente con una matriz 6x2, quedará una 9x2
 */
matriz concatenarMatricesEnVerticalI(matriz ma, matriz mb, int a, int c, int bd)
{
	matriz  result; int i, j;

	if (ma == NULL) return NULL;
	for (i = 0; i < a; i++) if (ma[i] == NULL) return NULL;

	if (mb == NULL) return NULL;
	for (i = 0; i < c; i++) if (mb[i] == NULL) return NULL;

	if (NULL == (result = malloc((a+c) * sizeof(vector)))) return NULL;
	for (i = 0; i < (a+c); i++) if (NULL == (result[i] = malloc(bd * sizeof(int)))) return NULL;
	for (i = 0; i < a; i++)
		for (j = 0; j < bd; j++)
			result[i][j] = ma[i][j];
	for (i = 0; i < c; i++)
		for (j = 0; j < bd; j++)
			result[i + a][j] = mb[i][j];
	return result;
}

/**
 * Superpone dos matrices objeto de enteros de forma que se obtiene una matriz final igual de ancha y el doble de alta
 * @param ma (tipoMatriz): matriz objeto que quedará a la izquierda en la superposición
 * @param mb (tipoMatriz): matriz objeto que quedará a la derecha en la superposición
 * @return la primera matriz si se recibe NULL en alguno de los operandos o si las matrices no son compatibles, y la matriz \
 * [ma] \
 * [--] \
 * [mb] en caso contrario.
 * @example tipoMatriz m = concatenarMatricesEnVerticalI_O(ma, mb) // m = matrices ma y mb concatenadas verticalmente
 */
tipoMatriz concatenarMatricesEnVerticalI_O(tipoMatriz ma, tipoMatriz mb)
{
	tipoMatriz tMat;
	if(ma.columnas!=mb.columnas) return ma;
	tMat.filas=ma.filas+mb.filas;
	tMat.columnas=ma.columnas;
	tMat.matrix=concatenarMatricesEnVerticalI(ma.matrix, mb.matrix, ma.filas, mb.filas, mb.columnas);
	if(tMat.matrix==NULL) return ma;
	return tMat;
}

/**
 * Superpone dos matrices objeto de reales de forma que se obtiene una matriz final igual de ancha y el doble de alta
 * @param ma (matrizf): matriz objeto que quedará a la izquierda en la superposición
 * @param mb (matrizf): matriz objeto que quedará a la derecha en la superposición
 * @param a (int): número de filas de la primera matriz
 * @param c (int): número de filas de la segunda matriz
 * @param bd (int): número de columnas de ambas matrices
 * @return NULL si se recibe NULL en alguno de los operandos o si las matrices no son compatibles, y la matriz \
 * [ma] \
 * [--] \
 * [mb] en caso contrario.
 * @example matrizf m = concatenarMatricesEnVerticalF(ma, mb, 3, 6, 2) // m = matriz 3x2 concatenada verticalmente con una matriz 6x2, quedará una 9x2
 */
matrizf concatenarMatricesEnVerticalF(matrizf ma, matrizf mb, int a, int c, int bd)
{
	matrizf result; int i, j;

	if (ma == NULL) return NULL;
	for (i = 0; i < a; i++) if (ma[i] == NULL) return NULL;

	if (mb == NULL) return NULL;
	for (i = 0; i < c; i++) if (mb[i] == NULL) return NULL;

	if (NULL == (result = malloc((a+c) * sizeof(vectorf)))) return NULL;
	for (i = 0; i < (a+c); i++) if (NULL == (result[i] = malloc(bd * sizeof(float)))) return NULL;
	for (i = 0; i < a; i++)
		for (j = 0; j < bd; j++)
			result[i][j] = ma[i][j];
	for (i = 0; i < c; i++)
		for (j = 0; j < bd; j++)
			result[i + a][j] = mb[i][j];
	return result;
}

/**
 * Superpone dos matrices objeto de reales de forma que se obtiene una matriz final igual de ancha y el doble de alta
 * @param ma (tipoMatrizf): matriz objeto que quedará a la izquierda en la superposición
 * @param mb (tipoMatrizf): matriz objeto que quedará a la derecha en la superposición
 * @return NULL si se recibe NULL en alguno de los operandos o si las matrices no son compatibles, y la matriz \
 * [ma] \
 * [--] \
 * [mb] en caso contrario.
 * @example tipoMatrizf m = concatenarMatricesEnVerticalF_O(ma, mb) // m = matrices ma y mb concatenadas verticalmente
 */
tipoMatrizf concatenarMatricesEnVerticalF_O(tipoMatrizf ma, tipoMatrizf mb)
{
    tipoMatrizf tMat;
	if(ma.columnas!=mb.columnas) return ma;
	tMat.filas=ma.filas+mb.filas;
	tMat.columnas=ma.columnas;
    tMat.matrix=concatenarMatricesEnVerticalF(ma.matrix, mb.matrix, ma.filas, mb.filas, mb.columnas);
	if(tMat.matrix==NULL) return ma;
	return tMat;
}

/**
 * Lee un vector de enteros de tamaño dado por teclado
 * @param n (int): número de elementos del vector
 * @param s (string): cadena que se imprimirá por pantalla para pedir la matriz
 * @return el vector obtenido
 * @example vector vec = leerVectorI(4, "Introduce los 4 elementos del vector: ");
 */
vector leerVectorI(int n, string s)
{
	matriz aux;
	aux = leerMatrizI(1, n, s);
	return *aux;
}

/**
 * Lee un vector de reales de tamaño dado por teclado
 * @param n (int): número de elementos del vector
 * @param s (string): cadena que se imprimirá por pantalla para pedir la matriz
 * @return el vector obtenido
 * @example vectorf vec = leerVectorF(4, "Introduce los 4 elementos del vector: ");
 */
vectorf leerVectorF(int n, string s)
{
	matrizf aux;
	aux = leerMatrizF(1, n, s);
	return *aux;
}

/**
 * Imprime un vector de enteros de tamaño dado por consola
 * @param vec (vector): referencia del vector que se va a imprimir
 * @param n (int): número de elementos del vector
 * @return void
 */
void imprimirVectorI(vector vec, int n)
{
	int i; 
	if (vec == NULL) return; 
	for (i = 0; i < n; i++) printf("%d\t", vec[i]);
}

/**
 * Imprime un vector de reales de tamaño dado por consola
 * @param vec (vectorf): referencia del vector que se va a imprimir
 * @param n (int): número de elementos del vector
 * @return void
 */
void imprimirVectorF(vectorf vec, int n)
{
	int i;
	if (vec == NULL) return; 
	for (i = 0; i < n; i++) printf("%f\t", vec[i]);
}

/**
 * Calcula el producto escalar de dos vectores de enteros dados
 * @param va (vector): referencia del primer vector del producto
 * @param vb (vector): referencia del segundo vector del producto
 * @param n (int): número de elementos de los vectores
 * @return el resultado de la operación
 * @example int a = productoEscalarI(va, vb, 7); // a = producto escalar entre dos vectores de 7 elementos
 */
int  productoEscalarI(vector  va, vector  vb, int n)
{
	int result = 0, i;
	for (i = 0; i < n; i++) result += va[i] * vb[i];
	return result;
}

/**
 * Calcula el producto escalar de dos vectores de reales dados
 * @param va (vectorf): referencia del primer vector del producto
 * @param vb (vectorf): referencia del segundo vector del producto
 * @param n (int): número de elementos de los vectores
 * @return el resultado de la operación
 * @example float a = productoEscalarF(va, vb, 7); // a = producto escalar entre dos vectores de 7 elementos
 */
float  productoEscalarF(vectorf va, vectorf vb, int n)
{
	float result = 0;int i;
	for (i = 0; i < n; i++) result += va[i] * vb[i];
	return result;
}

/**
 * Calcula el producto vectorial de dos vectores de enteros dados
 * @param va (vector): referencia del primer vector del producto
 * @param vb (vector): referencia del segundo vector del producto
 * @return el vector resultado de la operación
 * @example vector a = productoVectorialI(va, vb); // a = vector de 3 elementos resultado del producto vectorial entre dos vectores de 3 elementos
 */
vector  productoVectorialI(vector  a, vector  b)
{
	vector  resul;
	if (a == NULL || b == NULL) return NULL;
	if (NULL == (resul = malloc(3 * sizeof(int)))) return NULL;
	resul[0] = a[1] * b[2] - a[2] * b[1];
	resul[1] = b[0] * a[2] - b[2] * a[0];
	resul[2] = a[0] * b[1] - a[1] * b[0];
	return resul;
}

/**
 * Calcula el producto vectorial de dos vectores de reales dados
 * @param va (vectorf): referencia del primer vector del producto
 * @param vb (vectorf): referencia del segundo vector del producto
 * @return el vector resultado de la operación
 * @example vectorf a = productoVectorialF(va, vb); // a = vector de 3 elementos resultado del producto vectorial entre dos vectores de 3 elementos
 */
vectorf productoVectorialF(vectorf a, vectorf b)
{
	vectorf resul;
	if (a == NULL || b == NULL) return NULL;
	if (NULL == (resul = malloc(3 * sizeof(float)))) return NULL;
	resul[0] = a[1] * b[2] - a[2] * b[1];
	resul[1] = b[0] * a[2] - b[2] * a[0];
	resul[2] = a[0] * b[1] - a[1] * b[0];
	return resul;
}

/**
 * Calcula el determinante de una matriz cuadrada de enteros dada
 * @param m (matriz): matriz cuadrada cuyo determinante se calculará
 * @param orden (int): número de filas y columnas de la matriz
 * @return -INF si se da un error durante la operación, el resultado de la operación en caso contrario
 * @example int a = determinanteI(m, 8); // a = determinante de la matriz cuadrada de orden 8 'm'
 */
int determinanteI(matriz m, int orden)
{
	int i,j,k, factor=1, det=0; matriz nuevam;
    if(m==NULL) return -1;
	if (orden==1) return **m;
	
    for(i=0;i<orden;i++) 
	{
		if(NULL == (nuevam = malloc((orden-1) * sizeof(vector)))) return -INF;
		for(j=0;j<orden-1;j++) if (NULL == (nuevam[j] = malloc((orden-1) * sizeof(int)))) return -INF;
		
        for(j=1;j<orden;j++)
        {
            for (k=0;k<orden;k++)
            {
                if(k==i) continue;
                nuevam[j-1][k<i?k:(k-1)]=m[j][k];
            }
        }
        det+= factor*m[0][i]*determinanteI(nuevam, orden-1);
        factor*=-1;
		
		for(j=0;j<orden-1;j++) free(nuevam[j]);
		free(nuevam);
    }
	
    return det;
}

/**
 * Calcula el determinante de una matriz cuadrada de enteros dada
 * @param m (tipoMatriz): matriz cuadrada cuyo determinante se calculará
 * @return -INF si se da un error durante la operación o si la matriz no es cuadrada, y el resultado de la operación en caso contrario
 * @example int a = determinanteI_O(m); // a = determinante de la matriz cuadrada 'm'
 */
int determinanteI_O(tipoMatriz m) 
{
	if(m.filas!=m.columnas) return -INF;
	return determinanteI(m.matrix, m.filas);
}

/**
 * Calcula el determinante de una matriz cuadrada de reales dada
 * @param m (matrizf): matriz cuadrada cuyo determinante se calculará
 * @param orden (int): número de filas y columnas de la matriz
 * @return -INF si se da un error durante la operación, el resultado de la operación en caso contrario
 * @example float a = determinanteF(m, 8); // a = determinante de la matriz cuadrada de orden 8 'm'
 */
float determinanteF(matrizf m, int orden)
{
	int i,j,k;
	float factor=1, det=0;
	matrizf nuevam;
    if(m==NULL) return -1.0;
	if (orden==1) return **m;
	
    for(i=0; i<orden; i++) 
	{
		if(NULL == (nuevam = malloc((orden-1) * sizeof(vectorf )))) return -INF;
		for(j=0;j<orden-1;j++) if (NULL == (nuevam[j] = malloc((orden-1) * sizeof(float)))) return -INF;
		
        for(j=1;j<orden;j++)
        {
            for (k=0;k<orden;k++)
            {
                if(k==i) continue;
                nuevam[j-1][k<i?k:(k-1)]=m[j][k];
            }
        }
        det+= factor*m[0][i]*determinanteF(nuevam, orden-1);
        factor*=-1;
		
		for(j=0;j<orden-1;j++) free(nuevam[j]);
		free(nuevam);
    }
	
    return det;
}

/**
 * Calcula el determinante de una matriz cuadrada de reales dada
 * @param m (tipoMatrizf): matriz cuadrada cuyo determinante se calculará
 * @return -INF si se da un error durante la operación o si la matriz no es cuadrada, y el resultado de la operación en caso contrario
 * @example float a = determinanteF_O(m); // a = determinante de la matriz cuadrada 'm'
 */
float determinanteF_O(tipoMatrizf m) 
{
	if(m.filas!=m.columnas) return -INF;
	return determinanteF(m.matrix, m.filas);
}

/**
 * Concatena dos vectores de enteros dados
 * @param va (vector): vector que quedará a la izquierda en la concatenación
 * @param vb (vector): vector que quedará a la derecha en la concatenación
 * @return NULL si alguno de los vectores en NULL, el vector concatenado en caso contrario
 * @example vector vc = concatenarVectoresI(va, vb, 3, 2); // vc = concatenación del vector de 3 elementos 'va' y el vector de 2 elementos 'vb', tendrá 5 elementos
 */
vector  concatenarVectoresI(vector  va, vector  vb, int n, int m)
{
	int i; matriz  aux;
	if (va == NULL || vb == NULL) return NULL;
	aux = concatenarMatricesEnHorizontalI(&va, &vb, 1, n, m);
	return *aux;
}

/**
 * Concatena dos vectores de reales dados
 * @param va (vectorf): vector que quedará a la izquierda en la concatenación
 * @param vb (vectorf): vector que quedará a la derecha en la concatenación
 * @return NULL si alguno de los vectores en NULL, el vector concatenado en caso contrario
 * @example vectorf vc = concatenarVectoresF(va, vb, 3, 2); // vc = concatenación del vector de 3 elementos 'va' y el vector de 2 elementos 'vb', tendrá 5 elementos
 */
vectorf concatenarVectoresF(vectorf va, vectorf vb, int n, int m)
{
	int i; matrizf aux;
	if (va == NULL || vb == NULL) return NULL;
	aux = concatenarMatricesEnHorizontalF(&va, &vb, 1, n, m);
	return *aux;
}

nodo* creaNodo(tipoInfo info)
{
	nodo* n;
	if (NULL == (n = malloc(sizeof(nodo)))) return NULL;
	n->info = info;
	n->sig = NULL;
	return n;
} //Crea una lista con un solo nodo

nodo* creaNodo2(tipoInfo2 info)
{
	nodo* n;
	if (NULL == (n = malloc(sizeof(nodo)))) return NULL;
	n->info2 = info;
	n->sig = NULL;
	return n;
} //Crea una lista con un solo nodo

nodo* creaNodo3(tipoInfo3 info)
{
	nodo* n;
	if (NULL == (n = malloc(sizeof(nodo)))) return NULL;
	n->info3 = info;
	n->sig = NULL;
	return n;
} //Crea una lista con un solo nodo

nodo* creaNodoI(int info)
{
	nodo* n;
	if (NULL == (n = malloc(sizeof(nodo)))) return NULL;
	n->info4 = info;
	n->sig = NULL;
	return n;
} //Crea una lista con un solo nodo

nodo* creaNodoF(float info)
{
	nodo* n;
	if (NULL == (n = malloc(sizeof(nodo)))) return NULL;
	n->info5 = info;
	n->sig = NULL;
	return n;
} //Crea una lista con un solo nodo

int annadirPrincipio(lista* list, tipoInfo info)
{
	nodo* aux, * nod;
	nod = creaNodo(info);
	if (list == NULL || nod == NULL) return FALLO;
	if (*list == NULL) { *list = nod; return EXITO; }
	aux = *list;
	*list = nod;
	(*list)->sig = aux;
	return EXITO;
}

int annadirPrincipio2(lista* list, tipoInfo2 info)
{
	nodo* aux, * nod;
	nod = creaNodo2(info);
	if (list == NULL || nod == NULL) return FALLO;
	if (*list == NULL) { *list = nod; return EXITO; }
	aux = *list;
	*list = nod;
	(*list)->sig = aux;
	return EXITO;
}

int annadirPrincipio3(lista* list, tipoInfo3 info)
{
	nodo* aux, * nod;
	nod = creaNodo3(info);
	if (list == NULL || nod == NULL) return FALLO;
	if (*list == NULL) { *list = nod; return EXITO; }
	aux = *list;
	*list = nod;
	(*list)->sig = aux;
	return EXITO;
}

int annadirPrincipioI(lista* list, int info)
{
	nodo* aux, * nod;
	nod = creaNodoI(info);
	if (list == NULL || nod == NULL) return FALLO;
	if (*list == NULL) { *list = nod; return EXITO; }
	aux = *list;
	*list = nod;
	(*list)->sig = aux;
	return EXITO;
}

int annadirPrincipioF(lista* list, float info)
{
	nodo* aux, * nod;
	nod = creaNodoF(info);
	if (list == NULL || nod == NULL) return FALLO;
	if (*list == NULL) { *list = nod; return EXITO; }
	aux = *list;
	*list = nod;
	(*list)->sig = aux;
	return EXITO;
}

int annadirFinal(lista* list, tipoInfo info)
{
	nodo* aux, * nod;
	nod = creaNodo(info);
	if (list == NULL || nod == NULL) return FALLO;
	if (*list == NULL) { *list = nod; return EXITO; }
	aux = *list;
	while (aux->sig != NULL) aux = aux->sig;
	aux->sig = nod;
	return EXITO;
}

int annadirFinal2(lista* list, tipoInfo2 info)
{
	nodo* aux, * nod;
	nod = creaNodo2(info);
	if (list == NULL || nod == NULL) return FALLO;
	if (*list == NULL) { *list = nod; return EXITO; }
	aux = *list;
	while (aux->sig != NULL) aux = aux->sig;
	aux->sig = nod;
	return EXITO;
}

int annadirFinal3(lista* list, tipoInfo3 info)
{
	nodo* aux, * nod;
	nod = creaNodo3(info);
	if (list == NULL || nod == NULL) return FALLO;
	if (*list == NULL) { *list = nod; return EXITO; }
	aux = *list;
	while (aux->sig != NULL) aux = aux->sig;
	aux->sig = nod;
	return EXITO;
}

int annadirFinalI(lista* list, int info)
{
	nodo* aux, * nod;
	nod = creaNodoI(info);
	if (list == NULL || nod == NULL) return FALLO;
	if (*list == NULL) { *list = nod; return EXITO; }
	aux = *list;
	while (aux->sig != NULL) aux = aux->sig;
	aux->sig = nod;
	return EXITO;
}

int annadirFinalF(lista* list, float info)
{
	nodo* aux, * nod;
	nod = creaNodoF(info);
	if (list == NULL || nod == NULL) return FALLO;
	if (*list == NULL) { *list = nod; return EXITO; }
	aux = *list;
	while (aux->sig != NULL) aux = aux->sig;
	aux->sig = nod;
	return EXITO;
}

int annadirEnMedio(lista* list, int i, tipoInfo info)
{
	nodo* aux, * ant, * p; int j = 0;
	p = creaNodo(info);
	if (list == NULL || p == NULL) return FALLO;
	if (*list == NULL) { *list = p; return EXITO; }
	if (i <= 0) return annadirPrincipio(list, info);
	if (i >= tamannoDeLaLista(**list)) return annadirFinal(list, info);
	aux = *list;
	while (j < i)
	{
		ant = aux;
		aux = aux->sig;
		j++;
	}
	ant->sig = p;
	p->sig = aux;
	return EXITO;
}

int annadirEnMedio2(lista* list, int i, tipoInfo2 info)
{
	nodo* aux, * ant, * p; int j = 0;
	p = creaNodo2(info);
	if (list == NULL || p == NULL) return FALLO;
	if (*list == NULL) { *list = p; return EXITO; }
	if (i <= 0) return annadirPrincipio2(list, info);
	if (i >= tamannoDeLaLista(**list)) return annadirFinal2(list, info);
	aux = *list;
	while (j < i)
	{
		ant = aux;
		aux = aux->sig;
		j++;
	}
	ant->sig = p;
	p->sig = aux;
	return EXITO;
}

int annadirEnMedio3(lista* list, int i, tipoInfo3 info)
{
	nodo* aux, * ant, * p; int j = 0;
	p = creaNodo3(info);
	if (list == NULL || p == NULL) return FALLO;
	if (*list == NULL) { *list = p; return EXITO; }
	if (i <= 0) return annadirPrincipio3(list, info);
	if (i >= tamannoDeLaLista(**list)) return annadirFinal3(list, info);
	aux = *list;
	while (j < i)
	{
		ant = aux;
		aux = aux->sig;
		j++;
	}
	ant->sig = p;
	p->sig = aux;
	return EXITO;
}

int annadirEnMedioI(lista* list, int i, int info)
{
	nodo* aux, * ant, * p; int j = 0;
	p = creaNodoI(info);
	if (list == NULL || p == NULL) return FALLO;
	if (*list == NULL) { *list = p; return EXITO; }
	if (i <= 0) return annadirPrincipioI(list, info);
	if (i >= tamannoDeLaLista(**list)) return annadirFinalI(list, info);
	aux = *list;
	while (j < i)
	{
		ant = aux;
		aux = aux->sig;
		j++;
	}
	ant->sig = p;
	p->sig = aux;
	return EXITO;
}

int annadirEnMedioF(lista* list, int i, float info)
{
	nodo* aux, * ant, * p; int j = 0;
	p = creaNodoF(info);
	if (list == NULL || p == NULL) return FALLO;
	if (*list == NULL) { *list = p; return EXITO; }
	if (i <= 0) return annadirPrincipioF(list, info);
	if (i >= tamannoDeLaLista(**list)) return annadirFinalF(list, info);
	aux = *list;
	while (j < i)
	{
		ant = aux;
		aux = aux->sig;
		j++;
	}
	ant->sig = p;
	p->sig = aux;
	return EXITO;
}

void verLista(nodo n)
{
	NUEVA_LINEA;
	printf("[");
	while (n.sig != NULL)
	{
		print(n.info);
		printf(", ");
		n = *n.sig;
	}
	print(n.info);
	printf("]");
	NUEVA_LINEA;
}

void verLista2(nodo n)
{
	NUEVA_LINEA;
	print("[");
	while (n.sig != NULL)
	{
		print(n.info2);
		print(", ");
		n = *(n.sig);
	}
	print(n.info2);
	print("]");
	NUEVA_LINEA;
}

void verLista3(nodo n)
{
	NUEVA_LINEA;
	printf("[");
	while (n.sig != NULL)
	{
		print(n.info3);
		printf(", ");
		n = *(n.sig);
	}
	print(n.info3);
	printf("]");
	NUEVA_LINEA;
}

void verListaI(nodo n)
{
	NUEVA_LINEA;
	printf("[");
	while (n.sig != NULL)
	{
		printf("%d, ", n.info4);
		n = *(n.sig);
	}
	printf("%d]", n.info4);
}

void verListaF(nodo n)
{
	NUEVA_LINEA;
	printf("[");
	while (n.sig != NULL)
	{
		printf("%f, ", n.info5);
		n = *(n.sig);
	}
	printf("%f]", n.info5);
}


int borrarPrincipio(lista *list)
{
		nodo *aux;
        if(list ==NULL) return FALLO;
        if(*list==NULL) return SUPERFALLO;
		aux=*list;
		*list=(*list)->sig;
		free(aux);
		return EXITO;
}

int borrarFinal(lista *list)
{
		nodo *aux, *ant;
        if(list ==NULL) return FALLO;
        if(*list==NULL) return FALLO;
		aux=*list;
		while(aux->sig!=NULL){ant=aux;aux=aux->sig;}
		ant->sig=NULL;
		free(aux);
		return EXITO;
}

int borrarValor(lista* list, tipoInfo info)
{
	nodo* aux, * ant; tipoInfo n;
	if (list == NULL) return FALLO;
	if (*list == NULL) return FALLO;
	aux = *list;
	n = (*list)->info;
	while (n != info && aux->sig != NULL)
	{
		ant = aux;
		aux = aux->sig;
		if (aux != NULL) n = aux->info;
	}
	if (aux->info != info) return SUPERFALLO;
	ant->sig = aux->sig;
	free(aux);
	return EXITO;
} //Borra el PRIMER nodo que encuentre en la lista con el valor dado

int borrarValor2(lista* list, tipoInfo2 info)
{
	nodo* aux, * ant; tipoInfo2 n;
	if (list == NULL) return FALLO;
	if (*list == NULL) return FALLO;
	aux = *list;
	n = (*list)->info2;
	while (n != info && aux->sig != NULL)
	{
		ant = aux;
		aux = aux->sig;
		if (aux != NULL) n = aux->info2;
	}
	if (aux->info2 != info) return SUPERFALLO;
	ant->sig = aux->sig;
	free(aux);
	return EXITO;
} //Borra el PRIMER nodo que encuentre en la lista con el valor dado

int borrarValor3(lista* list, tipoInfo3 info)
{
	nodo* aux, * ant; tipoInfo3 n;
	if (list == NULL) return FALLO;
	if (*list == NULL) return FALLO;
	aux = *list;
	n = (*list)->info3;
	while (n != info && aux->sig != NULL)
	{
		ant = aux;
		aux = aux->sig;
		if (aux != NULL) n = aux->info3;
	}
	if (aux->info3 != info) return SUPERFALLO;
	ant->sig = aux->sig;
	free(aux);
	return EXITO;
} //Borra el PRIMER nodo que encuentre en la lista con el valor dado

int borrarValorI(lista* list, int info)
{
	nodo* aux, * ant; int n;
	if (list == NULL) return FALLO;
	if (*list == NULL) return FALLO;
	aux = *list;
	n = (*list)->info4;
	while (n != info && aux->sig != NULL)
	{
		ant = aux;
		aux = aux->sig;
		if (aux != NULL) n = aux->info4;
	}
	if (aux->info4 != info) return SUPERFALLO;
	ant->sig = aux->sig;
	free(aux);
	return EXITO;
} //Borra el PRIMER nodo que encuentre en la lista con el valor dado

int borrarValorF(lista* list, float info)
{
	nodo* aux, * ant; float n;
	if (list == NULL) return FALLO;
	if (*list == NULL) return FALLO;
	aux = *list;
	n = (*list)->info5;
	while (n != info && aux->sig != NULL)
	{
		ant = aux;
		aux = aux->sig;
		if (aux != NULL) n = aux->info5;
	}
	if (aux->info5 != info) return SUPERFALLO;
	ant->sig = aux->sig;
	free(aux);
	return EXITO;
} //Borra el PRIMER nodo que encuentre en la lista con el valor dado

int modificarValor(lista* list, tipoInfo info1, tipoInfo info2)
{
	nodo* aux;
	if (list == NULL) return FALLO;
	if (*list == NULL) return FALLO;
	aux = *list;
	while (aux != NULL && aux->info != info1) aux = aux->sig;
	if (aux == NULL) return SUPERFALLO;
	aux->info = info2;
	return EXITO;
} //Modifica el PRIMER nodo que encuentre en la lista con i1, a i2

int modificarValor2(lista* list,  tipoInfo2 info1, tipoInfo2 info2)
{
	nodo* aux;
	if (list == NULL) return FALLO;
	if (*list == NULL) return FALLO;
	aux = *list;
	while (aux != NULL && aux->info2 != info1) aux = aux->sig;
	if (aux == NULL) return SUPERFALLO;
	aux->info2 = info2;
	return EXITO;
} //Modifica el PRIMER nodo que encuentre en la lista con i1, a i2

int modificarValor3(lista* list, tipoInfo3 info1, tipoInfo3 info2)
{
	nodo* aux;
	if (list == NULL) return FALLO;
	if (*list == NULL) return FALLO;
	aux = *list;
	while (aux != NULL && aux->info3 != info1) aux = aux->sig;
	if (aux == NULL) return SUPERFALLO;
	aux->info3 = info2;
	return EXITO;
} //Modifica el PRIMER nodo que encuentre en la lista con i1, a i2

int modificarValorI(lista* list,  int info1, int info2)
{
	nodo* aux;
	if (list == NULL) return FALLO;
	if (*list == NULL) return FALLO;
	aux = *list;
	while (aux != NULL && aux->info4 != info1) aux = aux->sig;
	if (aux == NULL) return SUPERFALLO;
	aux->info4 = info2;
	return EXITO;
} //Modifica el PRIMER nodo que encuentre en la lista con i1, a i2

int modificarValorF(lista* list,  float info1, float info2)
{
	nodo* aux;
	if (list == NULL) return FALLO;
	if (*list == NULL) return FALLO;
	aux = *list;
	while (aux != NULL && aux->info5 != info1) aux = aux->sig;
	if (aux == NULL) return SUPERFALLO;
	aux->info5 = info2;
	return EXITO;
} //Modifica el PRIMER nodo que encuentre en la lista con i1, a i2

int vaciarLista(lista *l)
{
	if (l == NULL) return FALLO;
	if (*l == NULL) return FALLO;
	while(estaVacia(*l)==FALSE)
		if(borrarPrincipio(l))
					return FALLO;
	return EXITO;
}

int tamannoDeLaLista(nodo n)
{
        int i=1;
        while(n.sig!=NULL)
        {
			i++;
			n=*(n.sig);
        }
        return i;
}

boolean estaVacia(lista list) {return (list==NULL)?TRUE:FALSE;}

/**
 * Inicializa todos los campos internos de la lista enlazada. La lista enlazada no podrá usarse correctamente si esta función no es invocada.
 * @param tipo (tipoLista ref): lista que se va a inicializar
 * @return void
 * @example tipoLista tl; inicializarTipoLista(&tl);
 */
void inicializarTipoLista(tipoLista *tipo)
{
	if(tipo==NULL) return;
	tipo->lst = NULL;
	tipo->numElementos = 0;
	tipo->vacia = TRUE;
	tipo->borrarPpio = &borrarPpio;
	tipo->borrarFin = &borrarFin;
	tipo->vaciarLaLista = &vaciarLaLista;
	tipo->annadirPPio=NULL;
	tipo->annadirFin=NULL;
	tipo->annadirEnLugar=NULL;
	tipo->mostrarLista=NULL;
	tipo->borrarElValor=NULL;
	tipo->modificarElValor=NULL;
}

/**
 * Reinicializa todos los campos internos de la lista enlazada que ya ha sido utilizada. Es más eficiente que volver a invocar inicializarTipoLista
 * @param tipo (tipoLista ref): lista que se va a reinicializar
 * @return void
 * @example tipoLista tl; inicializarTipoLista(&tl); /-*operaciones*-/; reinicializarTipoLista(&tl);
 */
void reinicializarTipoLista(tipoLista *tipo)
{
	if(tipo==NULL) return;
	if (tipo->lst != NULL) vaciarLista(&(tipo->lst));
	tipo->lst = NULL;
	tipo->numElementos = 0;
	tipo->vacia = TRUE;
}


void mostrarLista(tipoLista* tipo)
{
	verLista(*(tipo->lst));
}

void mostrarLista2(tipoLista* tipo)
{
	verLista2(*(tipo->lst));
}

void mostrarLista3(tipoLista* tipo)
{
	verLista3(*(tipo->lst));
}

void mostrarListaI(tipoLista* tipo)
{
	verListaI(*(tipo->lst));
}

void mostrarListaF(tipoLista* tipo)
{
	verListaF(*(tipo->lst));
}

/**
 * coloca el tipo tipoInfo en la lista enlazada, el que se haya definido, y, si no se ha definido ninguno, será int por defecto
 * @param tipo (tipoLista ref): lista en la que se va a colocar el tipo tipoInfo
 * @return void
 * @example tipoLista tl; inicializarTipoLista(&tl); colocarTipoInfoEnLista(&tl);
 */
void colocarTipoInfoEnLista(tipoLista *tipo)
{
	if(tipo==NULL) return;
	tipo->annadirPPio = &annadirPPio;
	tipo->annadirFin = &annadirFin;
	tipo->annadirEnLugar = &annadirEnLugar;
	tipo->mostrarLista = &mostrarLista;
	tipo->borrarElValor = &borrarElValor;
	tipo->modificarElValor = &modificarElValor;
}

/**
 * coloca el tipo tipoInfo2 en la lista enlazada, el que se haya definido, y, si no se ha definido ninguno, será int por defecto
 * @param tipo (tipoLista ref): lista en la que se va a colocar el tipo tipoInfo2
 * @return void
 * @example tipoLista tl; inicializarTipoLista(&tl); colocarTipoInfo2EnLista(&tl);
 */
void colocarTipoInfo2EnLista(tipoLista *tipo)
{
	if(tipo==NULL) return;
	tipo->annadirPPio = &annadirPPio2;
	tipo->annadirFin = &annadirFin2;
	tipo->annadirEnLugar = &annadirEnLugar2;
	tipo->mostrarLista = &mostrarLista2;
	tipo->borrarElValor = &borrarElValor2;
	tipo->modificarElValor = &modificarElValor2;
}

/**
 * coloca el tipo tipoInfo3 en la lista enlazada, el que se haya definido, y, si no se ha definido ninguno, será int por defecto
 * @param tipo (tipoLista ref): lista en la que se va a colocar el tipo tipoInfo3
 * @return void
 * @example tipoLista tl; inicializarTipoLista(&tl); colocarTipoInfo3EnLista(&tl);
 */
void colocarTipoInfo3EnLista(tipoLista *tipo)
{
	if(tipo==NULL) return;
	tipo->annadirPPio = &annadirPPio3;
	tipo->annadirFin = &annadirFin3;
	tipo->annadirEnLugar = &annadirEnLugar3;
	tipo->mostrarLista = &mostrarLista3;
	tipo->borrarElValor = &borrarElValor3;
	tipo->modificarElValor = &modificarElValor3;
}

/**
 * coloca el tipo int en la lista enlazada
 * @param tipo (tipoLista ref): lista en la que se va a colocar el tipo tipoInfo
 * @return void
 * @example tipoLista tl; inicializarTipoLista(&tl); colocarTipoIntEnLista(&tl);
 */
void colocarTipoIntEnLista(tipoLista *tipo)
{
	if(tipo==NULL) return;
	tipo->annadirPPio = &annadirPPioI;
	tipo->annadirFin = &annadirFinI;
	tipo->annadirEnLugar = &annadirEnLugarI;
	tipo->mostrarLista = &mostrarListaI;
	tipo->borrarElValor = &borrarElValorI;
	tipo->modificarElValor = &modificarElValorI;
}

/**
 * coloca el tipo float en la lista enlazada
 * @param tipo (tipoLista ref): lista en la que se va a colocar el tipo float
 * @return void
 * @example tipoLista tl; inicializarTipoLista(&tl); colocarTipoFloatEnLista(&tl);
 */
void colocarTipoFloatEnLista(tipoLista *tipo)
{
	if(tipo==NULL) return;
	tipo->annadirPPio = &annadirPPioF;
	tipo->annadirFin = &annadirFinF;
	tipo->annadirEnLugar = &annadirEnLugarF;
	tipo->mostrarLista = &mostrarListaF;
	tipo->borrarElValor = &borrarElValorF;
	tipo->modificarElValor = &modificarElValorF;
}

int annadirPPio(tipoLista* tipo, ...)
{
	int retur;
    tipoInfo info;
    va_list fargs;
	va_start(fargs, tipo);
	info = va_arg(fargs, tipoInfo);
	va_end(fargs);
	retur = annadirPrincipio(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int annadirPPio2(tipoLista* tipo, ...)
{
	int retur;
    tipoInfo2 info;
    va_list fargs;
	va_start(fargs, tipo);
	info = va_arg(fargs, tipoInfo2);
	va_end(fargs);
	retur = annadirPrincipio2(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int annadirPPio3(tipoLista* tipo, ...)
{
	int retur;
    tipoInfo3 info;
    va_list fargs;
	va_start(fargs, tipo);
	info = va_arg(fargs, tipoInfo3);
	va_end(fargs);
	retur = annadirPrincipio3(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int annadirPPioI(tipoLista* tipo, ...)
{
	int retur;
    int info;
    va_list fargs;
	va_start(fargs, tipo);
	info = va_arg(fargs, int);
	va_end(fargs);
	retur = annadirPrincipioI(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int annadirPPioF(tipoLista* tipo, ...)
{
	int retur;
    float info;
    va_list fargs;
	va_start(fargs, tipo);
	info = (float) va_arg(fargs, double);
	va_end(fargs);
	retur = annadirPrincipioF(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int annadirFin(tipoLista* tipo, ...)
{
	int retur;
    tipoInfo info;
    va_list fargs;
	va_start(fargs, tipo);
	info = va_arg(fargs, tipoInfo);
	va_end(fargs);
	retur = annadirFinal(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int annadirFin2(tipoLista* tipo, ...)
{
	int retur;
    tipoInfo2 info;
    va_list fargs;
	va_start(fargs, tipo);
	info = va_arg(fargs, tipoInfo2);
	va_end(fargs);
	retur = annadirFinal2(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int annadirFin3(tipoLista* tipo, ...)
{
	int retur;
    tipoInfo3 info;
    va_list fargs;
	va_start(fargs, tipo);
	info = va_arg(fargs, tipoInfo3);
	va_end(fargs);
	retur = annadirFinal3(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int annadirFinI(tipoLista* tipo, ...)
{
	int retur;
    int info;
    va_list fargs;
	va_start(fargs, tipo);
	info = va_arg(fargs, int);
	va_end(fargs);
	retur = annadirFinalI(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int annadirFinF(tipoLista* tipo, ...)
{
	int retur;
    float info;
    va_list fargs;
	va_start(fargs, tipo);
	info = (float) va_arg(fargs, double);
	va_end(fargs);
	retur = annadirFinalF(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int annadirEnLugar(tipoLista* tipo, int lugar, ...)
{
	int retur;
    tipoInfo info;
    va_list fargs;
	va_start(fargs, lugar);
	info = va_arg(fargs, tipoInfo);
	va_end(fargs);
	retur = annadirEnMedio(&(tipo->lst), lugar, info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int annadirEnLugar2(tipoLista* tipo, int lugar, ...)
{
	int retur;
    tipoInfo2 info;
    va_list fargs;
	va_start(fargs, lugar);
	info = va_arg(fargs, tipoInfo2);
	va_end(fargs);
	retur = annadirEnMedio2(&(tipo->lst), lugar, info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int annadirEnLugar3(tipoLista* tipo, int lugar, ...)
{
	int retur;
    tipoInfo3 info;
    va_list fargs;
	va_start(fargs, lugar);
	info = va_arg(fargs, tipoInfo3);
	va_end(fargs);
	retur = annadirEnMedio3(&(tipo->lst), lugar, info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int annadirEnLugarI(tipoLista* tipo, int lugar, ...)
{
	int retur;
    int info;
    va_list fargs;
	va_start(fargs, lugar);
	info = va_arg(fargs, int);
	va_end(fargs);
	retur = annadirEnMedioI(&(tipo->lst), lugar, info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int annadirEnLugarF(tipoLista* tipo, int lugar, ...)
{
	int retur;
    float info;
    va_list fargs;
	va_start(fargs, lugar);
	info = (float) va_arg(fargs, double);
	va_end(fargs);
	retur = annadirEnMedioF(&(tipo->lst), lugar, info);
	if (retur == FALLO) return FALLO;
	tipo->vacia = FALSE;
	tipo->numElementos++;
	return EXITO;
}

int borrarPpio(tipoLista* tipo)
{
	int retur;
	retur = borrarPrincipio(&(tipo->lst));
	if (retur == FALLO) return FALLO;
	tipo->numElementos--;
	if (!tipo->numElementos) tipo->vacia = TRUE;
	return EXITO;
}

int borrarFin(tipoLista* tipo) 
{
	int retur;
	retur = borrarFinal(&(tipo->lst));
	if (retur == FALLO) return FALLO;
	tipo->numElementos--;
	if (!tipo->numElementos) tipo->vacia = TRUE;
	return EXITO;
}

int borrarElValor(tipoLista* tipo, ...)
{
	int retur;
    tipoInfo info;
    va_list fargs;
	va_start(fargs, tipo);
	info = va_arg(fargs, tipoInfo);
	va_end(fargs);
	retur = borrarValor(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	if (retur == EXITO)
	{
		tipo->numElementos--;
		if (!tipo->numElementos) tipo->vacia = TRUE;
	}
	return EXITO;
}

int borrarElValor2(tipoLista* tipo, ...)
{
	int retur;
    tipoInfo2 info;
    va_list fargs;
	va_start(fargs, tipo);
	info = va_arg(fargs, tipoInfo2);
	va_end(fargs);
	retur = borrarValor2(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	if (retur == EXITO)
	{
		tipo->numElementos--;
		if (!tipo->numElementos) tipo->vacia = TRUE;
	}
	return EXITO;
}

int borrarElValor3(tipoLista* tipo, ...)
{
	int retur;
    tipoInfo3 info;
    va_list fargs;
	va_start(fargs, tipo);
	info = va_arg(fargs, tipoInfo3);
	va_end(fargs);
	retur = borrarValor3(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	if (retur == EXITO)
	{
		tipo->numElementos--;
		if (!tipo->numElementos) tipo->vacia = TRUE;
	}
	return EXITO;
}

int borrarElValorI(tipoLista* tipo, ...)
{
	int retur;
    int info;
    va_list fargs;
	va_start(fargs, tipo);
	info = va_arg(fargs, int);
	va_end(fargs);
	retur = borrarValorI(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	if (retur == EXITO)
	{
		tipo->numElementos--;
		if (!tipo->numElementos) tipo->vacia = TRUE;
	}
	return EXITO;
}

int borrarElValorF(tipoLista* tipo, ...)
{
	int retur;
    float info;
    va_list fargs;
	va_start(fargs, tipo);
	info = (float) va_arg(fargs, double);
	va_end(fargs);
	retur = borrarValorF(&(tipo->lst), info);
	if (retur == FALLO) return FALLO;
	if (retur == EXITO)
	{
		tipo->numElementos--;
		if (!tipo->numElementos) tipo->vacia = TRUE;
	}
	return EXITO;
}

int modificarElValor(tipoLista* tipo, ...)
{
	int retur;
    tipoInfo info1, info2;
    va_list fargs;
	va_start(fargs, tipo);
	info1 = va_arg(fargs, tipoInfo);
	info2 = va_arg(fargs, tipoInfo);
	va_end(fargs);
	retur = modificarValor(&(tipo->lst), info1, info2);
	if (retur != EXITO) return FALLO;
	return EXITO;
}

int modificarElValor2(tipoLista* tipo, ...)
{
	int retur;
    tipoInfo2 info1, info2;
    va_list fargs;
	va_start(fargs, tipo);
	info1 = va_arg(fargs, tipoInfo2);
	info2 = va_arg(fargs, tipoInfo2);
	va_end(fargs);
	retur = modificarValor2(&(tipo->lst), info1, info2);
	if (retur != EXITO) return FALLO;
	return EXITO;
}

int modificarElValor3(tipoLista* tipo, ...)
{
	int retur;
    tipoInfo3 info1, info2;
    va_list fargs;
	va_start(fargs, tipo);
	info1 = va_arg(fargs, tipoInfo3);
	info2 = va_arg(fargs, tipoInfo3);
	va_end(fargs);
	retur = modificarValor3(&(tipo->lst), info1, info2);
	if (retur != EXITO) return FALLO;
	return EXITO;
}

int modificarElValorI(tipoLista* tipo, ...)
{
	int retur;
    int info1, info2;
    va_list fargs;
	va_start(fargs, tipo);
	info1 = va_arg(fargs, int);
	info2 = va_arg(fargs, int);
	va_end(fargs);
	retur = modificarValorI(&(tipo->lst), info1, info2);
	if (retur != EXITO) return FALLO;
	return EXITO;
}

int modificarElValorF(tipoLista* tipo, ...)
{
	int retur;
    float info1, info2;
    va_list fargs;
	va_start(fargs, tipo);
	info1 = (float) va_arg(fargs, double);
	info2 = (float) va_arg(fargs, double);
	va_end(fargs);
	retur = modificarValorF(&(tipo->lst), info1, info2);
	if (retur != EXITO) return FALLO;
	return EXITO;
}

int vaciarLaLista(tipoLista *tipo)
{
	int retur;
	retur = vaciarLista(&(tipo->lst));
	if (retur == FALLO) return FALLO;
	tipo->numElementos = 0;
	tipo->vacia = TRUE;
	return EXITO;
}

/**
 * Abre el fichero con la ruta especificada en el modo especificado de manera atómica y bloqueante
 * @param nombre (string): ruta del fichero que se quiere abrir
 * @param modo (string): valdrá solo '"r"', '"w"', '"a"', '"r+"', '"w+"' o '"a+"'
 * @return NULL si la ruta no existe o si no se puede abrir o bloquear el fichero, y el puntero al fichero abierto en caso contrario
 * @example FILE *f = abrirFpBloq("fichero.txt", "r");
 */
FILE* abrirFpBloq(string nombre, string modo)
{
    return fopen(nombre, modo);
}

/**
 * Cierra el fichero indicado y libera su bloqueo de manera atómica
 * @param f (FILE ref): puntero al fichero abierto
 * @return void
 * @example FILE *f = abrirFpBloq("fichero.txt", "r"); /-*operaciones*-/; cerrarFpBloq(f);
 */
void cerrarFpBloq(FILE* f)
{
    fclose(f);
}


void amplitud(int v_inicio, tipoGrafo *grafo)
{
  int w;
  arco *p;
  Cola c;
  colaCreaVacia(&c);
  colaInserta(v_inicio,&c);
  while (!colaVacia(&c))  {
        w =colaSuprime(&c);
        if (!grafo->directorio[w].alcanzado) {
                printf("%d ",w);
                grafo->directorio[w].alcanzado=1;
                p =grafo->directorio[w].lista;
                while (p!=NULL){
                        w = p->v;
                        colaInserta(w,&c);
                        p = p->sig;
                }
        }
  }

}

void verGrafo(tipoGrafo *g)
{  int i;
   arco *p;

   printf("\nGrafo  (Orden %d)\n\n",g->orden);
   printf("       alc gEnt oTop dist peso ant \n");
   printf("     +----+----+----+----+----+----+\n");

   for(i=1;i<=g->orden;i++)
   {  printf("  %2d | %2d | %2d | %2d |", i, g->directorio[i].alcanzado,
                       g->directorio[i].gradoEntrada, g->directorio[i].ordenTop);
       if (g->directorio[i].distancia == INF) printf("  * |");
       else   printf(" %2d |", g->directorio[i].distancia);
       if (g->directorio[i].peso == INF) printf("  * |");
       else   printf(" %2d |", g->directorio[i].peso);
       printf(" %2d |",g->directorio[i].anterior);
       p = g->directorio[i].lista;
       while (p != NULL)
       {   printf(" ->%2d", p->v);
           p = p->sig;
       }
       printf("\n");
   }
   printf("     +----+----+----+----+----+----+\n\n");
}

void iniciar(tipoGrafo *g){

        int i;
        arco *indice;
        for(i=1;i<=g->orden;i++){
                g->directorio[i].alcanzado = 0;
                g->directorio[i].anterior = 0;
                g->directorio[i].distancia = INF;
                g->directorio[i].peso = INF;
                g->directorio[i].ordenTop = 0;
                g->directorio[i].gradoEntrada = 0;
        }
        for(i=1; i<=g->orden; i++){
                indice = g->directorio[i].lista;
                while(indice != NULL){
                        g->directorio[indice->v].gradoEntrada++;
                        indice = indice->sig;
                }
        }

}
tipoGrafo* creaGrafo28(){
        int i;
        tipoGrafo *g = (tipoGrafo*) malloc(sizeof(tipoGrafo));
        arco *a,*b;
        g->orden = 7;

        for(i=1;i<=g->orden;i++){
                g->directorio[i].alcanzado = 0;
                g->directorio[i].anterior = 0;
                g->directorio[i].distancia = 0;
                g->directorio[i].peso = 0;
                g->directorio[i].ordenTop = 0;
                if(i!=6) g->directorio[i].lista =(arco*) malloc(sizeof(arco));
        }
  //V1
        g->directorio[1].gradoEntrada = 0;
        g->directorio[1].lista->peso = 1;
        g->directorio[1].lista->v = 2;

        a = (arco*)malloc(sizeof(arco));
        a->peso = 1;
        a->v = 3;
        b = (arco*)malloc(sizeof(arco));
        b->peso = 1;
        b->v = 4;
        b->sig = NULL;
        a->sig = b;
        g->directorio[1].lista->sig = a;

  //V2

        g->directorio[2].gradoEntrada = 1;
        g->directorio[2].lista->peso = 1;
        g->directorio[2].lista->v = 4;
        a = (arco*) malloc(sizeof(arco));
        a->peso = 1;
        a->v = 5;

        a->sig = NULL;
        g->directorio[2].lista->sig = a;

  //V3

    g->directorio[3].gradoEntrada = 1;
        g->directorio[3].lista->peso = 1;
        g->directorio[3].lista->v = 6;

        g->directorio[3].lista->sig = NULL;

  //V4

        g->directorio[4].gradoEntrada = 3;
        g->directorio[4].lista->peso = 1;
        g->directorio[4].lista->v = 3;
        a = (arco*) malloc(sizeof(arco));
        a->peso = 1;
        a->v = 6;

        b = (arco*) malloc(sizeof(arco));
        b->peso = 1;
        b->v = 7;

        b->sig = NULL;
        a->sig = b;
        g->directorio[4].lista->sig = a;

  //V5

        g->directorio[5].gradoEntrada = 1;
        g->directorio[5].lista->peso = 1;
        g->directorio[5].lista->v = 4;
        a = (arco*) malloc(sizeof(arco));
        a->peso = 1;
        a->v = 7;

        a->sig = NULL;
        g->directorio[5].lista->sig = a;

  //V6
        g->directorio[6].gradoEntrada = 3;
        g->directorio[6].lista = NULL;

  //V7

        g->directorio[7].gradoEntrada = 2;
        g->directorio[7].lista->peso = 1;
        g->directorio[7].lista->v = 6;

        g->directorio[7].lista->sig = NULL;


        return g;

}
void profundidad(int v_inicio,tipoGrafo *g){

        int w;
        arco *p;
        printf("%2d ",v_inicio);
        g->directorio[v_inicio].alcanzado = 1;
        p = g->directorio[v_inicio].lista;
        while(p != NULL){
                w = p->v;
                if(!g->directorio[w].alcanzado)
                        profundidad(w,g);
                p = p->sig;
        }
}

int ordenTop2(tipoGrafo *g){

        Cola c;
        int i,orden;
        int w;
        arco *p;


        iniciar(g);
        colaCreaVacia(&c);

        for( i = 1 ; i <= g->orden ;  i++)
                if(!g->directorio[i].gradoEntrada)
                                                                        colaInserta(i,&c);

        if(colaVacia(&c)) return -1;

        orden = 1;
        while(!colaVacia(&c)){
                i = colaSuprime(&c);
                g->directorio[i].ordenTop = orden;
                orden++;
                p = g->directorio[i].lista;
                while(p!=NULL){
                        w = p->v;
                        g->directorio[w].gradoEntrada--;
                        if(!g->directorio[w].gradoEntrada) colaInserta(w,&c);
                        p = p->sig;
                }
        }

                if(orden!=g->orden) return -1;

        for(i=1;i<=g->orden;i++)
                printf("%d:%d ",i,g->directorio[i].ordenTop);


        return 0;
}

void profundidadMejorado(int v_inicio, tipoGrafo * grafo)
{
        int i;

        iniciar(grafo);

        profundidad(v_inicio, grafo);

        for(i=1; i <= grafo->orden; i++)
                if(!grafo->directorio[i].alcanzado)
                        profundidad(i, grafo);
}
void amplitudMejorado(int v_inicio,tipoGrafo *grafo){
        int i;

        iniciar(grafo);

        amplitud(v_inicio, grafo);

        for(i=1; i <= grafo->orden; i++)
                if(!grafo->directorio[i].alcanzado)
                        amplitud(i, grafo);
}
int costeyTrayectoria(int vIni, int vFin, tipoGrafo *g){

        int *orden;
        int anterior;
        int i=0;
        int j;

        if(g->directorio[vFin].distancia==INF) return -1;
        if((orden =malloc(sizeof(int)*g->orden))==NULL){
                fprintf(stderr, "Error en reserva de memoria\n");
                return -2;
        }
        anterior = vFin;
        while(anterior!=vIni){
                orden[i] = anterior;
                anterior = g->directorio[anterior].anterior;
                i++;
        }
        orden[i] = anterior;
        printf("Camino: ");
        for(j=i;j>=0;j--) printf("%d ",orden[j]);
        free(orden);
        return g->directorio[vFin].distancia;
}

void todosCaminosMin(int vIni, tipoGrafo *g){
        int i;
        for(i=1;i<=g->orden;i++)
                if(i!=vIni)
                        printf("Distancia a %d desde %d: %d\n",i,vIni,costeyTrayectoria(vIni, i,g));
}

void dijkstra1(int vInicio, tipoGrafo *g){

        arco *p;
        int v,w;
        int i;
        iniciar(g);
        g->directorio[vInicio].distancia = 0;
        g->directorio[vInicio].anterior = 0;
        for(i=1;g->orden>=i;i++){
                v = buscarVerticeDistanciaMinimaNoAlcanzado(g);
                g->directorio[v].alcanzado = 1;
                p = g->directorio[v].lista;
                while(p!=NULL){
                        w = p->v;
                        if(!g->directorio[w].alcanzado){
                                if((g->directorio[v].distancia + p->peso) < (g->directorio[w].distancia)){
                                        g->directorio[w].distancia = g->directorio[v].distancia + p->peso;
                                        g->directorio[w].anterior = v;
                                }
                        }
                        p = p->sig;
                }
        }
}

void dijkstra2(int vInicio, tipoGrafo *g){

        arco *p;
        int v,w;
        Monticulo m;
        tipoElementoMonticulo x;
        int i,coste;
        iniciar(g);
        g->directorio[vInicio].distancia = 0;
        g->directorio[vInicio].anterior = 0;
        iniciaMonticulo(&m);
        x.clave = 0;
        x.informacion = vInicio;
        insertar(x,&m);
        while(!vacioMonticulo(m)){
                eliminarMinimo(&m,&x);
                if(!(g->directorio[x.informacion].alcanzado)){
                        v = x.informacion;
                        g->directorio[v].alcanzado = 1;
                        p = g->directorio[v].lista;
                        while(p!=NULL){
                                w = p->v;
                                if(!(g->directorio[w].alcanzado)){
                                        coste = g->directorio[v].distancia + p->peso;
                                        if(coste < (g->directorio[w].distancia)){
                                                g->directorio[w].distancia = coste;
                                                g->directorio[w].anterior = v;
                                                x.clave = coste;
                                                x.informacion = w;
                                                insertar(x,&m);
                                        }
                                }
                                p = p->sig;
                        }
                }
        }
}

/**
 * Busca el vértice con la distancia mínima no alcanzada en un grafo.
 * @param g Puntero al grafo
 * @return El vértice con la distancia mínima no alcanzada
 */
int buscarVerticeDistanciaMinimaNoAlcanzado(tipoGrafo *g){

        int i;
        int min=INF;
        int ver;

        for(i=1;i<=g->orden;i++)
                if(!g->directorio[i].alcanzado)
                        if(min>g->directorio[i].distancia){
                                min = g->directorio[i].distancia;
                                ver = i;
                                                                }

        return ver;
}

/**
 * Crea un nuevo grafo con los vértices y arcos especificados.
 * @return Puntero al nuevo grafo creado
 */
tipoGrafo* creaGrafo(){

        int i;
  arco  *p; arco *aux;
  tipoGrafo *g;

  g=(tipoGrafo *)calloc(1,sizeof(tipoGrafo));

  g->orden=11;

  // Lista de adyacencia del vértice 1
  p = (arco *)calloc(1,sizeof(arco));
        p->v = 2;
        p->peso = 13;
        g->directorio[1].lista=p;
        aux = p;
  p = (arco *)calloc(1,sizeof(arco));
          p->v = 6;
          p->peso = 2;
          aux->sig = p;
  p->sig=NULL;
  // Lista de adyacencia del vértice 2
  p = (arco *)calloc(1,sizeof(arco));
        p->v = 3;
        p->peso = 15;
        g->directorio[2].lista=p;
    p->sig=NULL;
  // Lista de adyacencia del vértice 3
  p = (arco *)calloc(1,sizeof(arco));
        p->v = 6;
        p->peso = 4;
        g->directorio[3].lista=p;
        aux = p;
  p= (arco *)calloc(1,sizeof(arco));
        p->v = 11;
        p->peso = 5;
        aux->sig=p;
  p->sig=NULL;
  // Lista de adyacencia del vértice 4
  p = (arco *)calloc(1,sizeof(arco));
        p->v = 1;
        p->peso = 25;
        g->directorio[4].lista=p;
        aux = p;
  p= (arco *)calloc(1,sizeof(arco));
        p->v = 5;
        p->peso = 2;
        aux->sig = p;
        aux = aux->sig;
  p = (arco *)calloc(1,sizeof(arco));
        p->v = 8;
        p->peso = 10;
        aux->sig = p;
        aux = aux->sig;
  p = (arco *)calloc(1,sizeof(arco));
        p->v = 9;
        p->peso = 4;
        aux->sig = p;
  p->sig=NULL;
// Lista de adyacencia del vértice 5

        g->directorio[5].lista=NULL;

// Lista de adyacencia del vértice 6
  p= (arco *)calloc(1,sizeof(arco));
        p->v = 2;
        p->peso = 3;
        g->directorio[6].lista=p;
        aux = p;
  p = (arco *)calloc(1,sizeof(arco));
        p->v = 5;
        p->peso = 2;
        aux->sig = p;
        aux = aux->sig;
  p = (arco *)calloc(1,sizeof(arco));
        p->v = 7;
        p->peso = 30;
        aux->sig = p;
        aux = aux->sig;
  p = (arco *)calloc(1,sizeof(arco));
        p->v = 10;
        p->peso = 4;
        aux->sig = p;
  p->sig=NULL;
// Lista de adyacencia del vértice 7
        g->directorio[7].lista=NULL;
// Lista de adyacencia del vértice 8
  p= (arco *)calloc(1,sizeof(arco));
        p->v = 9;
        p->peso = 6;
        g->directorio[8].lista=p;
    p->sig=NULL;
// Lista de adyacencia del vértice 9
  p= (arco *)calloc(1,sizeof(arco));
        p->v = 6;
        p->peso = 13;
        g->directorio[9].lista=p;
        aux = p;
  p = (arco *)calloc(1,sizeof(arco));
        p->v = 10;
        p->peso = 2;
        aux->sig = p;
  p->sig=NULL;
// Lista de adyacencia del vértice 10
  p= (arco *)calloc(1,sizeof(arco));
        p->v = 7;
        p->peso = 1;
        g->directorio[10].lista=p;
        aux = p;
  p = (arco *)calloc(1,sizeof(arco));
        p->v = 11;
        p->peso = 2;
        aux->sig = p;
  p->sig=NULL;
// Lista de adyacencia del vértice 11
        g->directorio[11].lista=NULL;

  return g;
}

/**
 * Inicializa un montículo.
 * @param m Puntero al montículo
 * @return void
 */
void iniciaMonticulo(Monticulo *m){m->tam=0;}

/**
 * Comprueba si un montículo está vacío.
 * @param m Montículo a comprobar
 * @return TRUE si está vacío, FALSE en caso contrario
 */
int vacioMonticulo(Monticulo m){return m.tam == 0;}

/**
 * Filtra un montículo de forma descendente.
 * @param m Puntero al montículo
 * @param i Índice del elemento a filtrar
 * @return void
 */
void filtradoDescendente(Monticulo *m, int i)
{
	int hijo,finFiltrado = 0;
	tipoElementoMonticulo temp;

	while((2*i <= m->tam) && (!finFiltrado)) //Controla que tenga un hijo
	{
		hijo = 2*i;
		if(hijo != m->tam)	// Controla que tenga hijo derecho tambien
		{
			if(m->elemento[hijo+1].clave < m->elemento[hijo].clave)
				hijo = hijo + 1; // Toma el menor de los hijos
		}
		if(m->elemento[i].clave > m->elemento[hijo].clave) // Clave padre > clave hijo
		{
			temp = m->elemento[hijo];
			m->elemento[hijo] = m->elemento[i];
			m->elemento[i] = temp;
			i = hijo;
		}
		else
			finFiltrado = 1;
	}
}

/**
 * Filtra un montículo de forma ascendente.
 * @param m Puntero al montículo
 * @param i Índice del elemento a filtrar
 * @return void
 */
void filtradoAscendente(Monticulo *m, int i)
{
	tipoElementoMonticulo temp;

	while(((m->elemento[i/2]).clave > (m->elemento[i]).clave) && (i >= 1)) // Clave padre > clave hijo
	{
		temp = m->elemento[i];
		m->elemento[i] = m->elemento[i/2];
		m->elemento[i/2] = temp;
		i = i/2; // Posiciona i en la raiz de la raiz
	}
}

/**
 * Inserta un elemento en un montículo.
 * @param x Elemento a insertar
 * @param m Puntero al montículo
 * @return 0 si se inserta correctamente, -1 si el montículo está lleno
 */
int insertar(tipoElementoMonticulo x, Monticulo *m)
{
	int i;

	if(m->tam == NUM_ELEMS_MONT) return -1;
	else
	{
		m->tam = m->tam + 1; // Incrementa el tamaño
		i = m->tam; // Posiciona donde se va a insertar el nuevo elemento
		m->elemento[i] = x; // Introduce en i el nuevo elemento
		filtradoAscendente(m,i); // Ordena el elemento introducido ASCENDENTEMENTE
	}

	return 0;
}

/**
 * Elimina el elemento mínimo de un montículo.
 * @param m Puntero al montículo
 * @param minimo Puntero al elemento mínimo
 * @return 0 si se elimina correctamente, -1 si el montículo está vacío
 */
int eliminarMinimo(Monticulo *m, tipoElementoMonticulo *minimo)
{
	int i;
	if(vacioMonticulo(*m)) return -1;
	else
	{
		*minimo = m->elemento[1]; // Pasa por referencia el valor minimo (el de posicion = 1)
		m->elemento[1] = m->elemento[m->tam];
		m->tam = m->tam - 1;
		i = 1;
		filtradoDescendente(m,i);
	}

	return 0;
}

/**
 * Decrementa la clave de un elemento en un montículo.
 * @param pos Posición del elemento
 * @param cantidad Cantidad a decrementar
 * @param m Puntero al montículo
 * @return void
 */
void decrementarClave(int pos, tipoClaveMonticulo cantidad, Monticulo *m)
{
	m->elemento[pos].clave = m->elemento[pos].clave - cantidad;

	filtradoAscendente(m,pos);
}

/**
 * Incrementa la clave de un elemento en un montículo.
 * @param pos Posición del elemento
 * @param cantidad Cantidad a incrementar
 * @param m Puntero al montículo
 * @return void
 */
void incrementarClave(int pos, tipoClaveMonticulo cantidad, Monticulo *m)
{
	m->elemento[pos].clave = m->elemento[pos].clave + cantidad;

	filtradoDescendente(m,pos);
}

/**
 * Comprueba si un montículo es válido.
 * @param m Montículo a comprobar
 * @return 1 si es válido, 0 en caso contrario
 */
int esMonticulo(Monticulo m)
{
	int i=1, activo=1;

	while(2*i < m.tam)
	{
		if(2*i != m.tam)
		{
			if((m.elemento[i].clave > m.elemento[2*i].clave) || (m.elemento[i].clave > m.elemento[2*i+1].clave)) // Padre mayor que sus dos hijos
				activo=0;
		}
		else
		{
			if(m.elemento[i].clave > m.elemento[2*i].clave)
				activo=0;
		}

		i = i * 2; // Avanza analizar hijo
	}

	return activo;
}

/**
 * Crea un montículo a partir de un vector.
 * @param m Puntero al montículo
 * @return void
 */
void crearMonticulo(Monticulo *m)
{
	int i,n;
	n = m->tam;

	for(i=n/2; i>=1; i--)
		filtradoDescendente(m,i);
}

/**
 * Ordena un montículo usando el algoritmo Heapsort.
 * @param m Puntero al montículo
 * @return void
 */
void heapsort(Monticulo *m)
{
    tipoElementoMonticulo *vector = malloc(m->tam * sizeof(tipoElementoMonticulo));
	int nElementos;
	int i;
	tipoElementoMonticulo elemento;

	nElementos = m->tam;

	crearMonticulo(m);
	
	for(i=0;i<nElementos;i++)
	{
		eliminarMinimo(m,&elemento);
		vector[i]=elemento;
	}
	for(i=0;i<nElementos;i++)
		insertar(vector[i],m);
    free(vector);
}

/**
 * Crea un nuevo nodo de árbol binario con la información dada.
 * @param info Información a almacenar en el nodo
 * @return Puntero al nuevo nodo creado, o NULL si hay error de memoria
 */
Arbol creaArbol(tipoInfoArbol info)
{
	tipoNodo * nuevo;
	if ((nuevo =(tipoNodo *)malloc(sizeof(tipoNodo)))==NULL) return NULL;
	nuevo->info=info;
	nuevo->izq=NULL;
	nuevo->der=NULL;
	return nuevo;
}

/**
 * Recorre un árbol binario en amplitud (por niveles) e imprime los nodos.
 * @param raiz Raíz del árbol a recorrer
 * @return void
 */
void amplitudArbol(Arbol raiz)
{
	ColaArbol c;
	tipoNodo *nodo;
	colaArbolCreaVacia(&c);
	nodo = raiz;
	if (raiz!=NULL) colaArbolInserta(nodo, &c);
	while (!colaArbolVacia(&c))
	{
		nodo = (Arbol) colaArbolSuprime(&c);
		printf(" %c ", nodo->info);
		if (nodo->izq!=NULL) colaArbolInserta(nodo->izq, &c);
		if (nodo->der!=NULL) colaArbolInserta(nodo->der, &c);
	}
}

/**
 * Recorre un árbol binario en preorden e imprime los nodos.
 * @param raiz Raíz del árbol a recorrer
 * @return void
 */
void preOrden(Arbol raiz)
{
	if (raiz!=NULL)
	{
		printf("%c ",raiz->info); // visitar nodo raiz - sacar valor
		preOrden(raiz->izq);
		preOrden(raiz->der);
	}
}

/**
 * Recorre un árbol binario en inorden e imprime los nodos.
 * @param raiz Raíz del árbol a recorrer
 * @return void
 */
void enOrden(Arbol raiz)
{
	if (raiz!=NULL)
	{
		enOrden(raiz->izq);
		printf("%c ",raiz->info);
		enOrden(raiz->der);
	}
}

/**
 * Recorre un árbol binario en postorden e imprime los nodos.
 * @param raiz Raíz del árbol a recorrer
 * @return void
 */
void postOrden(Arbol raiz)
{
	if (raiz!=NULL)
	{
		postOrden(raiz->izq);
		postOrden(raiz->der);
		printf("%c ",raiz->info);
	}
}

/**
 * Calcula la altura de un árbol binario.
 * @param raiz Raíz del árbol
 * @return Altura del árbol (número de niveles)
 */
int altura(Arbol raiz)
{
    int izq = -1, der = -1;
    
	if(raiz == NULL || (raiz->izq == NULL && raiz->der == NULL)) return 0; 
	
	izq = altura(raiz->izq);
	if(izq != -1) izq++;

	der = altura(raiz->der);
	if(der != -1) der++;

	if(der > izq) 	return der;
	else 			return izq;
}

/**
 * Sustituye todas las apariciones de un valor por otro en un árbol binario.
 * @param raiz Raíz del árbol
 * @param x Valor a buscar
 * @param y Valor por el que se sustituye
 * @return Número de sustituciones realizadas
 */
int sustituye(Arbol raiz, tipoInfoArbol x, tipoInfoArbol y)
{
	int sustituciones = 0;

	if(raiz == NULL) return 0;

	sustituciones = sustituciones + sustituye(raiz->izq, x, y);
	sustituciones = sustituciones + sustituye(raiz->der, x, y);

	if(raiz->info == x)
	{
		raiz->info = y;
		sustituciones++;
		return sustituciones;
	}

	return sustituciones;
}

/**
 * Cuenta el número de nodos de un árbol binario.
 * @param raiz Raíz del árbol
 * @return Número de nodos
 */
int numNodos(Arbol raiz)
{
	int nodos=-1; 

	if(raiz == NULL) return 0;
	
	nodos = numNodos(raiz->izq);
	if(nodos != -1) nodos++;
	nodos = nodos + numNodos(raiz->der);

	return nodos; 
}


/**
 * Cuenta el número de nodos hoja de un árbol binario.
 * @param raiz Raíz del árbol
 * @return Número de nodos hoja
 */
int numNodosHoja(Arbol raiz)
{
	int nodosHoja = 0;

	if(raiz == NULL) return 0;

    if(raiz->der == NULL && raiz->izq == NULL) return ++nodosHoja;

	nodosHoja = nodosHoja + numNodosHoja(raiz->der);
	nodosHoja = nodosHoja + numNodosHoja(raiz->izq);

	return nodosHoja;
}

/**
 * Cuenta el número de nodos internos de un árbol binario.
 * @param raiz Raíz del árbol
 * @return Número de nodos internos
 */
int numNodosInternos(Arbol raiz)
{
	int nodosInternos = 0;

    if(raiz == NULL && (raiz->der != NULL || raiz->izq != NULL))
	{
		++nodosInternos;
		nodosInternos = nodosInternos + numNodosInternos(raiz->der);
		nodosInternos = nodosInternos + numNodosInternos(raiz->izq);
	}
	return nodosInternos;
}

/**
 * Cuenta el número de nodos con un solo hijo en un árbol binario.
 * @param raiz Raíz del árbol
 * @return Número de nodos con un solo hijo
 */
int numHijoUnico(Arbol raiz)
{
	int numHijosUnicos = 0;

	if(raiz == NULL) return 0;
    if((raiz->der == NULL && raiz->izq != NULL) || (raiz->der != NULL && raiz->izq == NULL)) return ++numHijosUnicos;

	numHijosUnicos = numHijosUnicos + numHijoUnico(raiz->der);
	numHijosUnicos = numHijosUnicos + numHijoUnico(raiz->izq);

	return numHijosUnicos;
}

/**
 * Busca el nodo con el valor máximo en un árbol binario.
 * @param raiz Raíz del árbol
 * @return Puntero al nodo con el valor máximo, o NULL si el árbol está vacío
 */
Arbol buscarMax(Arbol raiz)
{
	Arbol temp, temp2;
	if(raiz != NULL)
	{
		temp = buscarMax(raiz->der);
		temp2 =	buscarMax(raiz->izq);
		if((temp2==NULL || raiz->info > temp2->info) && (temp==NULL || raiz->info > temp->info)) return raiz;
		return (temp > temp2)? temp:temp2;
	}
	return NULL;
}

/**
 * Busca el nodo con el valor mínimo en un árbol binario de búsqueda.
 * @param raiz Raíz del árbol
 * @return Puntero al nodo con el valor mínimo, o NULL si el árbol está vacío
 */
Arbol buscarMin(Arbol raiz) {
    if (raiz == NULL) return NULL;
    while (raiz->izq != NULL) raiz = raiz->izq;
    return raiz;
}

/**
 * Comprueba si dos árboles binarios son similares en estructura.
 * @param r1 Primer árbol
 * @param r2 Segundo árbol
 * @return TRUE si son similares, FALSE en caso contrario
 */
boolean similares(Arbol r1,Arbol r2)
{
	if(r1 == NULL && r2 == NULL) return TRUE;
	if(r1 != NULL && r2 != NULL) return(similares (r1->izq,r2->izq) && similares (r1->der,r2->der))?TRUE:FALSE;
	return FALSE;
}

/**
 * Comprueba si dos árboles binarios son equivalentes (estructura y valores).
 * @param r1 Primer árbol
 * @param r2 Segundo árbol
 * @return TRUE si son equivalentes, FALSE en caso contrario
 */
boolean equivalentes(Arbol r1,Arbol r2)
{
	if(r1 == NULL && r2 == NULL) return TRUE;
	if ((r1 != NULL && r2 != NULL)) return (r1->info == r2->info && equivalentes (r1->izq,r2->izq) && equivalentes (r1->der,r2->der))?TRUE:FALSE;
	return FALSE;
}

/**
 * Devuelve el árbol especular (espejo) de un árbol binario.
 * @param raiz Raíz del árbol
 * @return Nuevo árbol especular
 */
Arbol especular(Arbol raiz)
{
	if(raiz == NULL) return NULL;
	Arbol nuevoNodo = creaArbol(raiz->info);
	nuevoNodo->der = especular(raiz->izq);
	nuevoNodo->izq = especular(raiz->der);
	return nuevoNodo;
}

/**
 * Inicializa los campos de un grafo (wrapper de iniciar).
 * @param g Puntero al grafo
 * @return void
 */
void iniciarGrafo(tipoGrafo *g) {
    iniciar(g);
}

/**
 * Descompone un número en factores primos.
 * @param n Número a descomponer
 * @param factores Array de salida donde se guardan los factores primos
 * @return Número de factores encontrados
 */
int descomponerFactoresPrimos(int n, int *factores) {
    int count = 0;
    for (int i = 2; i * i <= n; i++) {
        while (n % i == 0) {
            factores[count++] = i;
            n /= i;
        }
    }
    if (n > 1) factores[count++] = n;
    return count;
}

// Devuelve el resto de dividir el polinomio entero entre (x - raiz) mediante Ruffini.
static int restoRuffiniInt(const int *coef, int grado, int raiz) {
    if (grado <= 0) return coef[0];
    int prev = coef[0];
    for (int i = 1; i < grado; i++) prev = prev * raiz + coef[i];
    return prev * raiz + coef[grado];
}

// Aplica Ruffini y reduce el polinomio en grado
static void ruffini(const int *coef, int grado, int raiz, int *nuevo) {
    nuevo[0] = coef[0];
    for (int i = 1; i < grado; i++)
        nuevo[i] = nuevo[i-1] * raiz + coef[i];
}

/**
 * Descompone un polinomio en raíces enteras usando Ruffini.
 * @param coef Coeficientes del polinomio (grado+1 elementos, mayor a menor)
 * @param grado Grado del polinomio
 * @param raices Array de salida donde se guardan las raíces encontradas
 * @return Número de raíces enteras encontradas
 * @example int raices[100], coef = [6,-3,7,0,-2,4]; descomponerPolinomioRuffini(coef, 5, raices);
 */
int descomponerPolinomioRuffini(const int *coef, int grado, int *raices) {
    int *temp = malloc((grado+1) * sizeof(int));
    int actual_grado = grado;
    int *actual = malloc((grado+1) * sizeof(int));
    for (int i = 0; i <= grado; i++) actual[i] = coef[i];
    int num_raices = 0;
    while (actual_grado > 0) {
        int cte = actual[actual_grado];
        int encontrado = 0;
        for (int d = 1; d <= abs(cte); d++) {
            if (cte % d == 0) {
                for (int signo = -1; signo <= 1; signo += 2) {
                    int r = d * signo;
                    if (restoRuffiniInt(actual, actual_grado, r) == 0) {
                        raices[num_raices++] = r;
                        ruffini(actual, actual_grado, r, temp);
                        for (int i = 0; i < actual_grado; i++) actual[i] = temp[i];
                        actual_grado--;
                        encontrado = 1;
                        break;
                    }
                }
            }
            if (encontrado) break;
        }
        if (!encontrado) break;
    }
    free(temp);
    free(actual);
    return num_raices;
}

// Función auxiliar para calcular el factorial de un número
static long factorial(int n) {
    if (n < 0) return 0;
    long res = 1;
    for (int i = 2; i <= n; i++) res *= i;
    return res;
}

long combinaciones(int n, int m) {
    if (m < 0 || n < 0 || m > n) return 0;
    return factorial(n) / (factorial(m) * factorial(n - m));
}

long combinacionesConRepeticion(int n, int m) {
    // C'(n, m) = C(n + m - 1, m)
    if (n <= 0 || m < 0) return 0;
    return combinaciones(n + m - 1, m);
}

long variaciones(int n, int m) {
    if (m < 0 || n < 0 || m > n) return 0;
    long res = 1;
    for (int i = 0; i < m; i++) res *= (n - i);
    return res;
}

long variacionesConRepeticion(int n, int m) {
    if (n < 0 || m < 0) return 0;
    long res = 1;
    for (int i = 0; i < m; i++) res *= n;
    return res;
}

long permutaciones(int n) {
    if (n < 0) return 0;
    return factorial(n);
}

/**
 * Calcula permutaciones con repeticiones: P(n; m1, m2, ..., mk)
 * @param n Total de elementos
 * @param ms Array de repeticiones
 * @param k Número de repeticiones (tamaño de ms)
 * @return Número de permutaciones o -1 si suma(ms) > n
 * @example int ms[] = {2, 2, 1}; int result = permutacionesConRepeticion(8, ms, 3)
 */
long permutacionesConRepeticion(int n, const int *ms, int k) {
    int suma = 0;
    for (int i = 0; i < k; i++) suma += ms[i];
    if (suma > n) return -1;
    long res = factorial(n);
    for (int i = 0; i < k; i++) res /= factorial(ms[i]);
    return res;
}

/**
 * Genera un valor aleatorio según una distribución binomial B(n, p)
 * @param n Número de ensayos
 * @param p Probabilidad de éxito en cada ensayo (0 <= p <= 1)
 * @return Número de éxitos
 * @example int x = aleatorioBinomial(10, 0.5); // x entre 0 y 10
 */
int aleatorioBinomial(int n, double p) {
    static int seeded = 0;
    if (!seeded) { srand((unsigned)time(NULL)); seeded = 1; }
    int x = 0;
    for (int i = 0; i < n; i++) {
        if ((double)rand() / RAND_MAX < p) x++;
    }
    return x;
}

/**
 * Genera un valor aleatorio según una distribución normal (Gaussiana) N(mu, sigma^2)
 * @param mu Media
 * @param sigma Desviación estándar
 * @return Valor aleatorio generado
 * @example double x = aleatorioNormal(0, 1); // x ~ N(0,1)
 */
double aleatorioNormal(double mu, double sigma) {
    static int seeded = 0;
    if (!seeded) { srand((unsigned)time(NULL)); seeded = 1; }
    static int hasSpare = 0;
    static double spare;
    if (hasSpare) {
        hasSpare = 0;
        return mu + sigma * spare;
    }
    hasSpare = 1;
    double u, v, s;
    do {
        u = (double)rand() / RAND_MAX * 2.0 - 1.0;
        v = (double)rand() / RAND_MAX * 2.0 - 1.0;
        s = u * u + v * v;
    } while (s >= 1.0 || s == 0.0);
    s = sqrt(-2.0 * log(s) / s);
    spare = v * s;
    return mu + sigma * (u * s);
}

/**
 * Calcula el máximo común divisor (MCD) de dos números enteros usando el algoritmo de Euclides.
 * @param a Primer número
 * @param b Segundo número
 * @return MCD de a y b
 * @example int r = mcd(18, 24); // r = 6
 */
int mcd(int a, int b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

/**
 * Calcula el mínimo común múltiplo (MCM) de dos números enteros.
 * @param a Primer número
 * @param b Segundo número
 * @return MCM de a y b
 * @example int r = mcm(18, 24); // r = 72
 */
int mcm(int a, int b) {
    if (a == 0 || b == 0) return 0;
    int res = mcd(a, b);
    return a * b / res;
}

/**
 * Calcula el máximo común divisor (MCD) de dos números usando la descomposición en factores primos.
 * @param a Primer número
 * @param b Segundo número
 * @return MCD de a y b
 * @example int r = mcd_descp(18, 24); // r = 6
 */
int mcd_descp(int a, int b) {
    if (a == 0 || b == 0) return 0;
    int fa[32], fb[32];
    int na = descomponerFactoresPrimos(a < 0 ? -a : a, fa);
    int nb = descomponerFactoresPrimos(b < 0 ? -b : b, fb);
    int res = 1;
    int i = 0, j = 0;
    while (i < na && j < nb) {
        if (fa[i] == fb[j]) {
            res *= fa[i];
            i++; j++;
        } else if (fa[i] < fb[j]) {
            i++;
        } else {
            j++;
        }
    }
    return res;
}

/**
 * Calcula el mínimo común múltiplo (MCM) de dos números usando la descomposición en factores primos.
 * @param a Primer número
 * @param b Segundo número
 * @return MCM de a y b
 * @example int r = mcm_descp(18, 24); // r = 72
 */
int mcm_descp(int a, int b) {
    if (a == 0 || b == 0) return 0;
    int fa[32], fb[32];
    int na = descomponerFactoresPrimos(a < 0 ? -a : a, fa);
    int nb = descomponerFactoresPrimos(b < 0 ? -b : b, fb);
    int res = 1;
    int i = 0, j = 0;
    while (i < na || j < nb) {
        if (i < na && (j >= nb || fa[i] < fb[j])) {
            res *= fa[i];
            i++;
        } else if (j < nb && (i >= na || fb[j] < fa[i])) {
            res *= fb[j];
            j++;
        } else {
            res *= fa[i];
            i++; j++;
        }
    }
    return res;
}

/**
 * Calcula el máximo común divisor (MCD) de un array de números enteros.
 * Utiliza el algoritmo de Euclides de forma iterativa.
 * @param valores Array de enteros (no debe ser NULL)
 * @param n Número de elementos del array (debe ser mayor que 0)
 * @return MCD de todos los valores del array, o 0 si n <= 0
 * @example int nums[] = {12, 18, 24, 30}; int r = mcd_n(nums, 4); // r = 6
 */
int mcd_n(const int *valores, int n) 
{
    if (valores == NULL || n <= 0) return 0;
    int resultado = valores[0];
    for (int i = 1; i < n; i++) 
	{
        resultado = mcd(resultado, valores[i]);
        if (resultado == 1) break;
    }
    return resultado;
}

/**
 * Calcula el mínimo común múltiplo (MCM) de un array de números enteros.
 * Utiliza la relación mcm(a, b) = |a * b| / mcd(a, b) de forma iterativa.
 * @param valores Array de enteros (no debe ser NULL)
 * @param n Número de elementos del array (debe ser mayor que 0)
 * @return MCM de todos los valores del array, o 0 si n <= 0
 * @example int nums[] = {12, 18, 24, 30}; int r = mcm_n(nums, 4); // r = 120
 */
int mcm_n(const int *valores, int n) 
{
    if (valores == NULL || n <= 0) return 0;
    int resultado = valores[0];
    for (int i = 1; i < n; i++) 
	{
        resultado = mcm(resultado, valores[i]);
        if (resultado == 0) break;
    }
    return resultado;
}

/**
 * Calcula la distancia entre dos letras en el teclado QWERTY (solo letras a-z, case-insensitive)
 * se considera que la distancia vertical es 0.5 y la horizontal es 1
 * @param a Letra origen
 * @param b Letra destino
 * @return Distancia euclídea entre las letras en el teclado
 * @example float d = distanciaTecladoQWERTY('f', 't'); // d = 0.5
 */
float distanciaTecladoQWERTY(char a, char b) {
    static const char *filas[] = {"qwertyuiop", "asdfghjkl", "zxcvbnm"};
    int pos[2][2];
    char letras[2] = {a, b};
    for (int k = 0; k < 2; k++) 
    {
        char c = tolower(letras[k]);
        int found = 0;
        for (int f = 0; f < 3 && !found; f++) 
        {
            const char *row = filas[f];
            for (int col = 0; row[col]; col++) 
            {
                if (row[col] == c) 
                {
                    pos[k][0] = col;
                    pos[k][1] = f;
                    found = 1;
                    break;
                }
            }
        }
        if (!found) return -1.0f;
    }
    int dx = abs(pos[0][0] - pos[1][0]);
    int dy = abs(pos[0][1] - pos[1][1]);
    float dist = dx * 1.0f + dy * 0.5f;
    return dist;
}



// --- Algoritmos de planificación de procesos ---

/**
 * Inicializa un proceso con los valores dados.
 * @param p Puntero al proceso a inicializar
 * @param pid Identificador del proceso
 * @param turnoLlegada Instante en el que el proceso comienza a pedir ejecución
 * @param tiempoEjecucion Número de turnos que necesita para ejecutarse
 * @return EXITO si todo va bien, FALLO o SUPERFALLO si hay error
 * @example proceso p; inicializarProcesoPid(&p, 1, 0, 5);
 */
int inicializarProcesoPid(proceso *p, int pid, int turnoLlegada, int tiempoEjecucion) {
    if (!p || tiempoEjecucion < 0 || pid < 0 || turnoLlegada < 0) return SUPERFALLO;
    p->pid = pid;
    p->turnoLlegada = turnoLlegada;
    p->tiempoEjecucion = tiempoEjecucion;
    p->tiempoRestante = tiempoEjecucion;
    p->tiempoEspera = -1;
    p->tiempoRespuesta = -1;
    p->tiempoRetorno = -1;
    return EXITO;
}

/**
 * Planificación First Come First Serve (FCFS).
 * Ejecuta los procesos en orden de llegada, sin interrupciones.
 * Desempata por menor tiempoEjecucion y después por posición en el array.
 * @param sistema Estructura ssoo con los procesos y parámetros inicializados
 * @return ssoo actualizado tras la planificación
 */
ssoo proc_FCFS(ssoo sistema) {
    if (!sistema.procesos || sistema.numProcesos <= 0) { sistema.codigoError = SUPERFALLO; return sistema; }
    int turnos = 0, completados = 0, actual = -1;
    int totalTurnos = 0;
    for (int i = 0; i < sistema.numProcesos; i++)
        totalTurnos += sistema.procesos[i].tiempoEjecucion;
    int tamEjecutados = totalTurnos + 1;
    int *ejecutados = malloc(sizeof(int) * tamEjecutados);
    if (!ejecutados) { sistema.codigoError = SUPERFALLO; return sistema; }
    for (int i = 0; i < sistema.numProcesos; i++)
    {
        sistema.procesos[i].tiempoRestante = sistema.procesos[i].tiempoEjecucion;
        sistema.procesos[i].tiempoEspera = 0;
        sistema.procesos[i].tiempoRetorno = -1;
        sistema.procesos[i].tiempoRespuesta = -1;
    }
    int tiempo = 0;
    while (completados < sistema.numProcesos)
    {
        int elegido = -1;
        for (int i = 0; i < sistema.numProcesos; i++)
        {
            if (sistema.procesos[i].tiempoRestante > 0 && sistema.procesos[i].turnoLlegada <= tiempo)
            {
                if (elegido == -1 ||
                    sistema.procesos[i].turnoLlegada < sistema.procesos[elegido].turnoLlegada ||
                    (sistema.procesos[i].turnoLlegada == sistema.procesos[elegido].turnoLlegada &&
                     (sistema.procesos[i].tiempoEjecucion < sistema.procesos[elegido].tiempoEjecucion ||
                      (sistema.procesos[i].tiempoEjecucion == sistema.procesos[elegido].tiempoEjecucion && i < elegido))))
                {
                    elegido = i;
                }
            }
        }
        if (elegido == -1)
        {
            tiempo++;
            continue;
        }
        actual = elegido;
        while (sistema.procesos[actual].tiempoRestante > 0)
        {
            if (turnos >= tamEjecutados)
            {
                tamEjecutados *= 2;
                int *nuevo = realloc(ejecutados, sizeof(int) * tamEjecutados);
                if (!nuevo) { free(ejecutados); sistema.codigoError = SUPERFALLO; return sistema; }
                ejecutados = nuevo;
            }
            ejecutados[turnos++] = sistema.procesos[actual].pid;
            for (int j = 0; j < sistema.numProcesos; j++)
                if (j != actual && sistema.procesos[j].tiempoRestante > 0 && sistema.procesos[j].turnoLlegada <= tiempo)
                    sistema.procesos[j].tiempoEspera++;
            sistema.procesos[actual].tiempoRestante--;
            tiempo++;
        }
        sistema.procesos[actual].tiempoRetorno = tiempo - sistema.procesos[actual].turnoLlegada;
        sistema.procesos[actual].tiempoRespuesta = (float)(sistema.procesos[actual].tiempoEspera + sistema.procesos[actual].tiempoEjecucion) / sistema.procesos[actual].tiempoEjecucion;
        completados++;
    }
    sistema.numeroTotalTurnos = turnos;
    sistema.pidsTurnos = malloc(sizeof(int) * turnos);
    for (int i = 0; i < turnos; i++) sistema.pidsTurnos[i] = ejecutados[i];
    float suma = 0;
    for (int i = 0; i < sistema.numProcesos; i++) suma += sistema.procesos[i].tiempoRetorno * sistema.procesos[i].tiempoRetorno;
    sistema.tiempoPromedio = suma / sistema.numProcesos;
    float tiempoTotal = sistema.tiempoTurno;
    int ultimoProceso = ejecutados[0];
    for (int i = 1; i < sistema.numeroTotalTurnos; i++) {
        actual = ejecutados[i];
        if (ultimoProceso != actual) {
            tiempoTotal += sistema.tiempoCambioProceso;
        }
        tiempoTotal += sistema.tiempoTurno;
        ultimoProceso = actual;
    }
    sistema.tiempoTotal = tiempoTotal;
    sistema.codigoError = EXITO;
    free(ejecutados);
    return sistema;
}

/**
 * Planificación Round Robin (RR).
 * Ejecuta los procesos en orden de llegada, pero ningún proceso puede estar más de 'cuanto' turnos seguidos.
 * Desempata por menor turnoLlegada, luego menor tiempoEjecucion, luego posición en el array.
 * @param sistema Estructura ssoo con los procesos y parámetros inicializados
 * @return ssoo actualizado tras la planificación
 */
ssoo proc_RR(ssoo sistema) 
{
    if (!sistema.procesos || sistema.numProcesos <= 0 || sistema.cuanto <= 0) { sistema.codigoError = SUPERFALLO; return sistema; }
    int turnos = 0, completados = 0, actual = -1;
    int totalTurnos = 0;
    for (int i = 0; i < sistema.numProcesos; i++) totalTurnos += sistema.procesos[i].tiempoEjecucion;
    int tamEjecutados = totalTurnos + 1;
    int *ejecutados = malloc(sizeof(int) * tamEjecutados);
    if (!ejecutados) { sistema.codigoError = SUPERFALLO; return sistema; }
    Cola cola;
    colaCreaVacia(&cola);
    for (int i = 0; i < sistema.numProcesos; i++) 
	{
        sistema.procesos[i].tiempoRestante = sistema.procesos[i].tiempoEjecucion;
        sistema.procesos[i].tiempoEspera = 0;
        sistema.procesos[i].tiempoRetorno = -1;
        sistema.procesos[i].tiempoRespuesta = -1;
    }
    int tiempo = 0;
    int *enCola = calloc(sistema.numProcesos, sizeof(int));
    while (completados < sistema.numProcesos)
	{
        int *nuevos = malloc(sizeof(int) * sistema.numProcesos);
        int numNuevos = 0;
        for (int i = 0; i < sistema.numProcesos; i++)
            if (!enCola[i] && sistema.procesos[i].turnoLlegada <= tiempo && sistema.procesos[i].tiempoRestante > 0)
                nuevos[numNuevos++] = i;
        if (numNuevos > 1) {
            for (int i = 0; i < numNuevos-1; i++) {
                for (int j = i+1; j < numNuevos; j++) {
                    int a = nuevos[i], b = nuevos[j];
                    if (sistema.procesos[a].turnoLlegada > sistema.procesos[b].turnoLlegada ||
                        (sistema.procesos[a].turnoLlegada == sistema.procesos[b].turnoLlegada &&
                         (sistema.procesos[a].tiempoEjecucion > sistema.procesos[b].tiempoEjecucion ||
                          (sistema.procesos[a].tiempoEjecucion == sistema.procesos[b].tiempoEjecucion && a > b)))) {
                        int tmp = nuevos[i]; nuevos[i] = nuevos[j]; nuevos[j] = tmp;
                    }
                }
            }
        }
        for (int k = 0; k < numNuevos; k++) 
		{
            colaInserta(nuevos[k], &cola);
            enCola[nuevos[k]] = 1;
        }
        free(nuevos);
        if (colaVacia(&cola)) 
		{
            tiempo++;
            continue;
        }
        actual = colaSuprime(&cola);
        int quantum = 0;
        while (sistema.procesos[actual].tiempoRestante > 0 && quantum < sistema.cuanto) 
		{
            if (turnos >= tamEjecutados) 
			{
                tamEjecutados *= 2;
                int *nuevo = realloc(ejecutados, sizeof(int) * tamEjecutados);
                if (!nuevo) { free(ejecutados); sistema.codigoError = SUPERFALLO; return sistema; }
                ejecutados = nuevo;
            }
            ejecutados[turnos++] = sistema.procesos[actual].pid;
            for (int j = 0; j < sistema.numProcesos; j++)
                if (j != actual && sistema.procesos[j].tiempoRestante > 0 && sistema.procesos[j].turnoLlegada <= tiempo)
                    sistema.procesos[j].tiempoEspera++;
            sistema.procesos[actual].tiempoRestante--;
            tiempo++;
            quantum++;
            int *nuevos2 = malloc(sizeof(int) * sistema.numProcesos);
            int numNuevos2 = 0;
            for (int i = 0; i < sistema.numProcesos; i++)
                if (!enCola[i] && sistema.procesos[i].turnoLlegada <= tiempo && sistema.procesos[i].tiempoRestante > 0)
                    nuevos2[numNuevos2++] = i;
            if (numNuevos2 > 1) 
			{
                for (int i = 0; i < numNuevos2-1; i++) 
				{
                    for (int j = i+1; j < numNuevos2; j++) 
					{
                        int a = nuevos2[i], b = nuevos2[j];
                        if (sistema.procesos[a].turnoLlegada > sistema.procesos[b].turnoLlegada ||
                            (sistema.procesos[a].turnoLlegada == sistema.procesos[b].turnoLlegada &&
                             (sistema.procesos[a].tiempoEjecucion > sistema.procesos[b].tiempoEjecucion ||
                              (sistema.procesos[a].tiempoEjecucion == sistema.procesos[b].tiempoEjecucion && a > b)))){
								int tmp = nuevos2[i]; nuevos2[i] = nuevos2[j]; nuevos2[j] = tmp;
							  }
                    }
                }
            }
            for (int k = 0; k < numNuevos2; k++) 
			{
                colaInserta(nuevos2[k], &cola);
                enCola[nuevos2[k]] = 1;
            }
            free(nuevos2);
        }
        if (sistema.procesos[actual].tiempoRestante > 0) 
		{
            colaInserta(actual, &cola);
        } else 
		{
            sistema.procesos[actual].tiempoRetorno = tiempo - sistema.procesos[actual].turnoLlegada;
            sistema.procesos[actual].tiempoRespuesta = (float)(sistema.procesos[actual].tiempoEspera + sistema.procesos[actual].tiempoEjecucion) / sistema.procesos[actual].tiempoEjecucion;
            completados++;
        }
    }
    sistema.numeroTotalTurnos = turnos;
    sistema.pidsTurnos = malloc(sizeof(int) * turnos);
    for (int i = 0; i < turnos; i++) sistema.pidsTurnos[i] = ejecutados[i];
    float suma = 0;
    for (int i = 0; i < sistema.numProcesos; i++) suma += sistema.procesos[i].tiempoRetorno * sistema.procesos[i].tiempoRetorno;
    sistema.tiempoPromedio = suma / sistema.numProcesos;
    float tiempoTotal = sistema.tiempoTurno;
    int ultimoProceso = ejecutados[0];
    for (int i = 1; i < sistema.numeroTotalTurnos; i++) 
	{
        actual = ejecutados[i];
        if (ultimoProceso != actual) tiempoTotal += sistema.tiempoCambioProceso;
        tiempoTotal += sistema.tiempoTurno;
        ultimoProceso = actual;
    }
    sistema.tiempoTotal = tiempoTotal;
    sistema.codigoError = EXITO;
    free(ejecutados); free(enCola);
    return sistema;
}

/**
 * Planificación Shortest Process Next (SPN).
 * Ejecuta el proceso con menor tiempoEjecucion entre los listos. Desempata por llegada y posición.
 * @param sistema Estructura ssoo con los procesos y parámetros inicializados
 * @return ssoo actualizado tras la planificación
 */
ssoo proc_SPN(ssoo sistema) 
{
    if (!sistema.procesos || sistema.numProcesos <= 0) { sistema.codigoError = SUPERFALLO; return sistema; }
    int turnos = 0, completados = 0, actual = -1;
    int totalTurnos = 0;
    for (int i = 0; i < sistema.numProcesos; i++) totalTurnos += sistema.procesos[i].tiempoEjecucion;
    int tamEjecutados = totalTurnos + 1;
    int *ejecutados = malloc(sizeof(int) * tamEjecutados);
    if (!ejecutados) { sistema.codigoError = SUPERFALLO; return sistema; }
    for (int i = 0; i < sistema.numProcesos; i++) 
	{
        sistema.procesos[i].tiempoRestante = sistema.procesos[i].tiempoEjecucion;
        sistema.procesos[i].tiempoEspera = 0;
        sistema.procesos[i].tiempoRetorno = -1;
        sistema.procesos[i].tiempoRespuesta = -1;
    }
    int tiempo = 0;
    while (completados < sistema.numProcesos) 
	{
        int elegido = -1;
        for (int i = 0; i < sistema.numProcesos; i++) 
		{
            if (sistema.procesos[i].tiempoRestante > 0 && sistema.procesos[i].turnoLlegada <= tiempo) 
			{
                if (elegido == -1 ||
                    sistema.procesos[i].tiempoEjecucion < sistema.procesos[elegido].tiempoEjecucion ||
                    (sistema.procesos[i].tiempoEjecucion == sistema.procesos[elegido].tiempoEjecucion &&
                     (sistema.procesos[i].turnoLlegada < sistema.procesos[elegido].turnoLlegada ||
                      (sistema.procesos[i].turnoLlegada == sistema.procesos[elegido].turnoLlegada && i < elegido))))
                    	elegido = i;
            }
        }
        if (elegido == -1) { tiempo++; continue; }
        int actual = elegido;
        while (sistema.procesos[actual].tiempoRestante > 0) 
		{
            if (turnos >= tamEjecutados) 
			{
                tamEjecutados *= 2;
                int *nuevo = realloc(ejecutados, sizeof(int) * tamEjecutados);
                if (!nuevo) { free(ejecutados); sistema.codigoError = SUPERFALLO; return sistema; }
                ejecutados = nuevo;
            }
            ejecutados[turnos++] = sistema.procesos[actual].pid;
            for (int j = 0; j < sistema.numProcesos; j++)
                if (j != actual && sistema.procesos[j].tiempoRestante > 0 && sistema.procesos[j].turnoLlegada <= tiempo)
                    sistema.procesos[j].tiempoEspera++;
            sistema.procesos[actual].tiempoRestante--;
            tiempo++;
        }
        sistema.procesos[actual].tiempoRetorno = tiempo - sistema.procesos[actual].turnoLlegada;
        sistema.procesos[actual].tiempoRespuesta = (float)(sistema.procesos[actual].tiempoEspera + sistema.procesos[actual].tiempoEjecucion) / sistema.procesos[actual].tiempoEjecucion;
        completados++;
    }
    sistema.numeroTotalTurnos = turnos;
    sistema.pidsTurnos = malloc(sizeof(int) * turnos);
    for (int i = 0; i < turnos; i++) sistema.pidsTurnos[i] = ejecutados[i];
    float suma = 0;
    for (int i = 0; i < sistema.numProcesos; i++) suma += sistema.procesos[i].tiempoRetorno * sistema.procesos[i].tiempoRetorno;
    sistema.tiempoPromedio = suma / sistema.numProcesos;
    float tiempoTotal = sistema.tiempoTurno;
    int ultimoProceso = ejecutados[0];
    for (int i = 1; i < sistema.numeroTotalTurnos; i++) 
	{
        actual = ejecutados[i];
        if (ultimoProceso != actual) tiempoTotal += sistema.tiempoCambioProceso;
        tiempoTotal += sistema.tiempoTurno;
        ultimoProceso = actual;
    }
    sistema.tiempoTotal = tiempoTotal;
    sistema.codigoError = EXITO;
    free(ejecutados);
    return sistema;
}

/**
 * Planificación Shortest Remaining Next (SRN).
 * Ejecuta el proceso con menor tiempoRestante entre los listos. Desempata por llegada y posición.
 * @param sistema Estructura ssoo con los procesos y parámetros inicializados
 * @return ssoo actualizado tras la planificación
 */
ssoo proc_SRN(ssoo sistema) 
{
    if (!sistema.procesos || sistema.numProcesos <= 0) { sistema.codigoError = SUPERFALLO; return sistema; }
    int turnos = 0, completados = 0, actual = -1;
    int totalTurnos = 0;
    for (int i = 0; i < sistema.numProcesos; i++) totalTurnos += sistema.procesos[i].tiempoEjecucion;
    int tamEjecutados = totalTurnos + 1;
    int *ejecutados = malloc(sizeof(int) * tamEjecutados);
    if (!ejecutados) { sistema.codigoError = SUPERFALLO; return sistema; }
    for (int i = 0; i < sistema.numProcesos; i++) 
	{
        sistema.procesos[i].tiempoRestante = sistema.procesos[i].tiempoEjecucion;
        sistema.procesos[i].tiempoEspera = 0;
        sistema.procesos[i].tiempoRetorno = -1;
        sistema.procesos[i].tiempoRespuesta = -1;
    }
    int tiempo = 0;
    while (completados < sistema.numProcesos) 
	{
        int elegido = -1;
        for (int i = 0; i < sistema.numProcesos; i++) {
            if (sistema.procesos[i].tiempoRestante > 0 && sistema.procesos[i].turnoLlegada <= tiempo) 
			{
                if (elegido == -1 ||
                    sistema.procesos[i].tiempoRestante < sistema.procesos[elegido].tiempoRestante ||
                    (sistema.procesos[i].tiempoRestante == sistema.procesos[elegido].tiempoRestante &&
                     (sistema.procesos[i].turnoLlegada < sistema.procesos[elegido].turnoLlegada ||
                      (sistema.procesos[i].turnoLlegada == sistema.procesos[elegido].turnoLlegada && i < elegido)))) 
                        elegido = i;
            }
        }
        if (elegido == -1) { tiempo++; continue; }
        int actual = elegido;
        if (turnos >= tamEjecutados) 
		{
            tamEjecutados *= 2;
            int *nuevo = realloc(ejecutados, sizeof(int) * tamEjecutados);
            if (!nuevo) { free(ejecutados); sistema.codigoError = SUPERFALLO; return sistema; }
            ejecutados = nuevo;
        }
        ejecutados[turnos++] = sistema.procesos[actual].pid;
        for (int j = 0; j < sistema.numProcesos; j++)
            if (j != actual && sistema.procesos[j].tiempoRestante > 0 && sistema.procesos[j].turnoLlegada <= tiempo)
                sistema.procesos[j].tiempoEspera++;
        sistema.procesos[actual].tiempoRestante--;
        tiempo++;
        if (sistema.procesos[actual].tiempoRestante == 0) 
		{
            sistema.procesos[actual].tiempoRetorno = tiempo - sistema.procesos[actual].turnoLlegada;
            sistema.procesos[actual].tiempoRespuesta = (float)(sistema.procesos[actual].tiempoEspera + sistema.procesos[actual].tiempoEjecucion) / sistema.procesos[actual].tiempoEjecucion;
            completados++;
        }
    }
    sistema.numeroTotalTurnos = turnos;
    sistema.pidsTurnos = malloc(sizeof(int) * turnos);
    for (int i = 0; i < turnos; i++) sistema.pidsTurnos[i] = ejecutados[i];
    float suma = 0;
    for (int i = 0; i < sistema.numProcesos; i++) suma += sistema.procesos[i].tiempoRetorno * sistema.procesos[i].tiempoRetorno;
    sistema.tiempoPromedio = suma / sistema.numProcesos;
    float tiempoTotal = sistema.tiempoTurno;
    int ultimoProceso = ejecutados[0];
    for (int i = 1; i < sistema.numeroTotalTurnos; i++) 
	{
		actual = ejecutados[i];
        if (ultimoProceso != actual) tiempoTotal += sistema.tiempoCambioProceso;
        tiempoTotal += sistema.tiempoTurno;
        ultimoProceso = actual;
    }
    sistema.tiempoTotal = tiempoTotal;
    sistema.codigoError = EXITO;
    free(ejecutados);
    return sistema;
}

/**
 * Planificación Highest Response Ratio Next (HRRN).
 * Ejecuta el proceso con menor tiempoRespuesta entre los listos. Desempata por llegada y posición.
 * @param sistema Estructura ssoo con los procesos y parámetros inicializados
 * @return ssoo actualizado tras la planificación
 
 */
ssoo proc_HRRN(ssoo sistema) 
{
    if (!sistema.procesos || sistema.numProcesos <= 0) { sistema.codigoError = SUPERFALLO; return sistema; }
    int turnos = 0, completados = 0, actual = -1;
    int totalTurnos = 0;
    for (int i = 0; i < sistema.numProcesos; i++) totalTurnos += sistema.procesos[i].tiempoEjecucion;
    int tamEjecutados = totalTurnos + 1;
    int *ejecutados = malloc(sizeof(int) * tamEjecutados);
    if (!ejecutados) { sistema.codigoError = SUPERFALLO; return sistema; }
    for (int i = 0; i < sistema.numProcesos; i++) 
	{
        sistema.procesos[i].tiempoRestante = sistema.procesos[i].tiempoEjecucion;
        sistema.procesos[i].tiempoEspera = 0;
        sistema.procesos[i].tiempoRetorno = -1;
        sistema.procesos[i].tiempoRespuesta = -1;
    }
    int tiempo = 0;
    while (completados < sistema.numProcesos) 
	{
        int elegido = -1;
        float mejorRespuesta = -1.0f;
        for (int i = 0; i < sistema.numProcesos; i++) 
		{
            if (sistema.procesos[i].tiempoRestante > 0 && sistema.procesos[i].turnoLlegada <= tiempo) 
			{
                float respuesta = (float)(sistema.procesos[i].tiempoEspera + sistema.procesos[i].tiempoEjecucion) / sistema.procesos[i].tiempoEjecucion;
                if (elegido == -1 || respuesta > mejorRespuesta ||
                    (respuesta == mejorRespuesta &&
                     (sistema.procesos[i].turnoLlegada < sistema.procesos[elegido].turnoLlegada ||
                      (sistema.procesos[i].turnoLlegada == sistema.procesos[elegido].turnoLlegada && i < elegido)))) 
						{
							elegido = i;
							mejorRespuesta = respuesta;
						}
            }
        }
        if (elegido == -1) { tiempo++; continue; }
        actual = elegido;
        if (turnos >= tamEjecutados) 
		{
            tamEjecutados *= 2;
            int *nuevo = realloc(ejecutados, sizeof(int) * tamEjecutados);
            if (!nuevo) { free(ejecutados); sistema.codigoError = SUPERFALLO; return sistema; }
            ejecutados = nuevo;
        }
        ejecutados[turnos++] = sistema.procesos[actual].pid;
        for (int j = 0; j < sistema.numProcesos; j++)
            if (j != actual && sistema.procesos[j].tiempoRestante > 0 && sistema.procesos[j].turnoLlegada <= tiempo)
                sistema.procesos[j].tiempoEspera++;
        sistema.procesos[actual].tiempoRestante--;
        tiempo++;
        if (sistema.procesos[actual].tiempoRestante == 0)
		{
            sistema.procesos[actual].tiempoRetorno = tiempo - sistema.procesos[actual].turnoLlegada;
            sistema.procesos[actual].tiempoRespuesta = (float)(sistema.procesos[actual].tiempoEspera + sistema.procesos[actual].tiempoEjecucion) / sistema.procesos[actual].tiempoEjecucion;
            completados++;
        }
    }
    sistema.numeroTotalTurnos = turnos;
    sistema.pidsTurnos = malloc(sizeof(int) * turnos);
    for (int i = 0; i < turnos; i++) sistema.pidsTurnos[i] = ejecutados[i];
    float suma = 0;
    for (int i = 0; i < sistema.numProcesos; i++) suma += sistema.procesos[i].tiempoRetorno * sistema.procesos[i].tiempoRetorno;
    sistema.tiempoPromedio = suma / sistema.numProcesos;
    float tiempoTotal = sistema.tiempoTurno;
    int ultimoProceso = ejecutados[0];
    for (int i = 1; i < sistema.numeroTotalTurnos; i++) 
	{
        actual = ejecutados[i];
        if (ultimoProceso != actual) tiempoTotal += sistema.tiempoCambioProceso;
        tiempoTotal += sistema.tiempoTurno;
        ultimoProceso = actual;
    }
    sistema.tiempoTotal = tiempoTotal;
    sistema.codigoError = EXITO;
    free(ejecutados);
    return sistema;
}

/**
 * Planificación Retroalimentación (RA).
 * Mezcla de HRRN y RR, usando el cuanto para limitar la ejecución continua.
 * @param sistema Estructura ssoo con los procesos y parámetros inicializados
 * @return ssoo actualizado tras la planificación
 */
ssoo proc_RA(ssoo sistema) 
{
    if (!sistema.procesos || sistema.numProcesos <= 0 || sistema.cuanto <= 0) { sistema.codigoError = SUPERFALLO; return sistema; }
    int turnos = 0, completados = 0, actual = -1;
    int totalTurnos = 0;
    for (int i = 0; i < sistema.numProcesos; i++) totalTurnos += sistema.procesos[i].tiempoEjecucion;
    int tamEjecutados = totalTurnos + 1;
    int *ejecutados = malloc(sizeof(int) * tamEjecutados);
    if (!ejecutados) { sistema.codigoError = SUPERFALLO; return sistema; }
    Cola cola;
    colaCreaVacia(&cola);
    for (int i = 0; i < sistema.numProcesos; i++) 
	{
        sistema.procesos[i].tiempoRestante = sistema.procesos[i].tiempoEjecucion;
        sistema.procesos[i].tiempoEspera = 0;
        sistema.procesos[i].tiempoRetorno = -1;
        sistema.procesos[i].tiempoRespuesta = -1;
    }
    int tiempo = 0;
    int *enCola = calloc(sistema.numProcesos, sizeof(int));
    while (completados < sistema.numProcesos) 
	{
        for (int i = 0; i < sistema.numProcesos; i++) 
		{
            if (!enCola[i] && sistema.procesos[i].turnoLlegada <= tiempo && sistema.procesos[i].tiempoRestante > 0) 
			{
                colaInserta(i, &cola);
                enCola[i] = 1;
            }
        }
        if (colaVacia(&cola)) { tiempo++; continue; }
        // Selección del proceso con mayor ratio de respuesta, desempate por llegada y posición
        tipoCeldaC *mejorCelda = cola.frente, *antMejor = NULL, *ant = NULL, *act = cola.frente;
        float mejorResp = -1.0f;
        while (act) 
		{
            int idx = act->elemento;
            float resp = (float)(sistema.procesos[idx].tiempoEspera + sistema.procesos[idx].tiempoEjecucion) / sistema.procesos[idx].tiempoEjecucion;
            if (mejorCelda == NULL || resp > mejorResp || (resp == mejorResp &&
                    (sistema.procesos[idx].turnoLlegada < sistema.procesos[mejorCelda->elemento].turnoLlegada ||
                     (sistema.procesos[idx].turnoLlegada == sistema.procesos[mejorCelda->elemento].turnoLlegada && idx < mejorCelda->elemento)))) 
			{
                mejorCelda = act;
                mejorResp = resp;
                antMejor = ant;
            }
            ant = act;
            act = act->sig;
        }
        // Sacar el proceso seleccionado de la cola
        if (antMejor) antMejor->sig = mejorCelda->sig;
        else cola.frente = mejorCelda->sig;
        if (mejorCelda == cola.fondo) cola.fondo = antMejor;
        actual = mejorCelda->elemento;
        free(mejorCelda);
        int quantum = 0;
        while (sistema.procesos[actual].tiempoRestante > 0 && quantum < sistema.cuanto) 
		{
            if (turnos >= tamEjecutados)
			{
                tamEjecutados *= 2;
                int *nuevo = realloc(ejecutados, sizeof(int) * tamEjecutados);
                if (!nuevo) { free(ejecutados); sistema.codigoError = SUPERFALLO; return sistema; }
                ejecutados = nuevo;
            }
            ejecutados[turnos++] = sistema.procesos[actual].pid;
            for (int j = 0; j < sistema.numProcesos; j++)
                if (j != actual && sistema.procesos[j].tiempoRestante > 0 && sistema.procesos[j].turnoLlegada <= tiempo)
                    sistema.procesos[j].tiempoEspera++;
            sistema.procesos[actual].tiempoRestante--;
            tiempo++;
            quantum++;
            for (int i = 0; i < sistema.numProcesos; i++) 
			{
                if (!enCola[i] && sistema.procesos[i].turnoLlegada <= tiempo && sistema.procesos[i].tiempoRestante > 0) 
				{
                    colaInserta(i, &cola);
                    enCola[i] = 1;
                }
            }
        }
        if (sistema.procesos[actual].tiempoRestante > 0) 
		{
            colaInserta(actual, &cola);
        } else 
		{
            sistema.procesos[actual].tiempoRetorno = tiempo - sistema.procesos[actual].turnoLlegada;
            sistema.procesos[actual].tiempoRespuesta = (float)(sistema.procesos[actual].tiempoEspera + sistema.procesos[actual].tiempoEjecucion) / sistema.procesos[actual].tiempoEjecucion;
            completados++;
        }
    }
    sistema.numeroTotalTurnos = turnos;
    sistema.pidsTurnos = malloc(sizeof(int) * turnos);
    for (int i = 0; i < turnos; i++) sistema.pidsTurnos[i] = ejecutados[i];
    float suma = 0;
    for (int i = 0; i < sistema.numProcesos; i++) suma += sistema.procesos[i].tiempoRetorno * sistema.procesos[i].tiempoRetorno;
    sistema.tiempoPromedio = suma / sistema.numProcesos;
    float tiempoTotal = sistema.tiempoTurno;
    int ultimoProceso = ejecutados[0];
    for (int i = 1; i < sistema.numeroTotalTurnos; i++) 
	{
        actual = ejecutados[i];
        if (ultimoProceso != actual) tiempoTotal += sistema.tiempoCambioProceso;
        tiempoTotal += sistema.tiempoTurno;
        ultimoProceso = actual;
    }
    sistema.tiempoTotal = tiempoTotal;
    sistema.codigoError = EXITO;
    free(ejecutados); free(enCola);
    return sistema;
}






/**
 * Pausa la ejecución hasta que el usuario pulse Intro.
 * Mensaje fijo: "Pulsa intro para continuar..."
 * No depende del sistema operativo.
 * @return void
 */
void alwaysPause(void) {
    printf("Pulsa intro para continuar...");
    int c;
    do { c = getchar(); } while (c != '\n' && c != EOF);
}



/******************************* ORDENACIÓN CLÁSICA *******************************/

/**
 * Ordena un vector de enteros usando el algoritmo Bubble Sort.
 * @param v Vector de enteros
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int bubbleSortI(int *v, int n)
{
    if (!v || n < 1) return FALLO;
    int i, j, tmp;
    for (i = 0; i < n-1; i++) 
        for (j = 0; j < n-i-1; j++) 
            if (v[j] > v[j+1])
                tmp = v[j]; v[j] = v[j+1]; v[j+1] = tmp;
    return EXITO;
}

/**
 * Ordena un vector de floats usando el algoritmo Bubble Sort.
 * @param v Vector de floats
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int bubbleSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int i, j;
    float tmp;
    for (i = 0; i < n-1; i++)
        for (j = 0; j < n-i-1; j++)
            if (v[j] > v[j+1])
                tmp = v[j]; v[j] = v[j+1]; v[j+1] = tmp;
    return EXITO;
}

/**
 * Ordena un vector de enteros usando el algoritmo Selection Sort.
 * @param v Vector de enteros
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int selectionSortI(int *v, int n)
{
    if (!v || n < 1) return FALLO;
    int i, j, min, tmp;
    for (i = 0; i < n-1; i++) 
	{
        min = i;
        for (j = i+1; j < n; j++)
            if (v[j] < v[min]) min = j;
        tmp = v[i]; v[i] = v[min]; v[min] = tmp;
    }
    return EXITO;
}
/**
 * Ordena un vector de floats usando el algoritmo Selection Sort.
 * @param v Vector de floats
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int selectionSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int i, j, min;
    float tmp;
    for (i = 0; i < n-1; i++) 
	{
        min = i;
        for (j = i+1; j < n; j++)
            if (v[j] < v[min]) min = j;
        tmp = v[i]; v[i] = v[min]; v[min] = tmp;
    }
    return EXITO;
}

/**
 * Ordena un vector de enteros usando el algoritmo Insertion Sort.
 * @param v Vector de enteros
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int insertionSortI(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int i, j, key;
    for (i = 1; i < n; i++) 
	{
        key = v[i];
        j = i - 1;
        while (j >= 0 && v[j] > key)
		{
            v[j+1] = v[j];
            j--;
        }
        v[j+1] = key;
    }
    return EXITO;
}
/**
 * Ordena un vector de floats usando el algoritmo Insertion Sort.
 * @param v Vector de floats
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int insertionSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int i, j;
    float key;
    for (i = 1; i < n; i++) 
	{
        key = v[i];
        j = i - 1;
        while (j >= 0 && v[j] > key) 
		{
            v[j+1] = v[j];
            j--;
        }
        v[j+1] = key;
    }
    return EXITO;
}

// --- MERGE SORT AUXILIARES ---
static void mergeI(int *v, int l, int m, int r) 
{
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;
    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));
    for (i = 0; i < n1; i++) L[i] = v[l + i];
    for (j = 0; j < n2; j++) R[j] = v[m + 1 + j];
    i = 0; j = 0; k = l;
    while (i < n1 && j < n2) 
	{
        if (L[i] <= R[j]) v[k++] = L[i++];
        else v[k++] = R[j++];
    }
    while (i < n1) v[k++] = L[i++];
    while (j < n2) v[k++] = R[j++];
    free(L); free(R);
}
static void mergeSortRecI(int *v, int l, int r) 
{
    if (l < r) 
	{
        int m = l + (r - l) / 2;
        mergeSortRecI(v, l, m);
        mergeSortRecI(v, m+1, r);
        mergeI(v, l, m, r);
    }
}
static void mergeF(float *v, int l, int m, int r) 
{
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;
    float *L = malloc(n1 * sizeof(float));
    float *R = malloc(n2 * sizeof(float));
    for (i = 0; i < n1; i++) L[i] = v[l + i];
    for (j = 0; j < n2; j++) R[j] = v[m + 1 + j];
    i = 0; j = 0; k = l;
    while (i < n1 && j < n2) 
	{
        if (L[i] <= R[j]) v[k++] = L[i++];
        else v[k++] = R[j++];
    }
    while (i < n1) v[k++] = L[i++];
    while (j < n2) v[k++] = R[j++];
    free(L); free(R);
}
static void mergeSortRecF(float *v, int l, int r) 
{
    if (l < r) 
	{
        int m = l + (r - l) / 2;
        mergeSortRecF(v, l, m);
        mergeSortRecF(v, m+1, r);
        mergeF(v, l, m, r);
    }
}
/**
 * Ordena un vector de enteros usando el algoritmo Merge Sort.
 * @param v Vector de enteros
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int mergeSortI(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    mergeSortRecI(v, 0, n-1);
    return EXITO;
}
/**
 * Ordena un vector de floats usando el algoritmo Merge Sort.
 * @param v Vector de floats
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int mergeSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    mergeSortRecF(v, 0, n-1);
    return EXITO;
}

// --- QUICK SORT AUXILIARES ---
static int partitionI(int *v, int low, int high) 
{
    int pivot = v[high];
    int i = (low - 1), tmp;
    for (int j = low; j < high; j++) 
	{
        if (v[j] < pivot) 
		{
            i++;
            tmp = v[i]; v[i] = v[j]; v[j] = tmp;
        }
    }
    tmp = v[i+1]; v[i+1] = v[high]; v[high] = tmp;
    return i+1;
}
static void quickSortRecI(int *v, int low, int high) 
{
    if (low < high) 
	{
        int pi = partitionI(v, low, high);
        quickSortRecI(v, low, pi - 1);
        quickSortRecI(v, pi + 1, high);
    }
}
static int partitionF(float *v, int low, int high) 
{
    float pivot = v[high];
    int i = (low - 1);
    float tmp;
    for (int j = low; j < high; j++) 
	{
        if (v[j] < pivot) 
		{
            i++;
            tmp = v[i]; v[i] = v[j]; v[j] = tmp;
        }
    }
    tmp = v[i+1]; v[i+1] = v[high]; v[high] = tmp;
    return i+1;
}
static void quickSortRecF(float *v, int low, int high) 
{
    if (low < high) 
	{
        int pi = partitionF(v, low, high);
        quickSortRecF(v, low, pi - 1);
        quickSortRecF(v, pi + 1, high);
    }
}
/**
 * Ordena un vector de enteros usando el algoritmo Quick Sort.
 * @param v Vector de enteros
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int quickSortI(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    quickSortRecI(v, 0, n-1);
    return EXITO;
}
/**
 * Ordena un vector de floats usando el algoritmo Quick Sort.
 * @param v Vector de floats
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int quickSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    quickSortRecF(v, 0, n-1);
    return EXITO;
}

/**
 * Ordena un vector de enteros usando el algoritmo Shell Sort.
 * @param v Vector de enteros
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int shellSortI(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int gap, i, j, temp;
    for (gap = n/2; gap > 0; gap /= 2) 
	{
        for (i = gap; i < n; i++) 
		{
            temp = v[i];
            for (j = i; j >= gap && v[j-gap] > temp; j -= gap)  v[j] = v[j-gap];
            v[j] = temp;
        }
    }
    return EXITO;
}
/**
 * Ordena un vector de floats usando el algoritmo Shell Sort.
 * @param v Vector de floats
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int shellSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int gap, i, j;
    float temp;
    for (gap = n/2; gap > 0; gap /= 2) 
	{
        for (i = gap; i < n; i++) 
		{
            temp = v[i];
            for (j = i; j >= gap && v[j-gap] > temp; j -= gap) v[j] = v[j-gap];
            v[j] = temp;
        }
    }
    return EXITO;
}

/**
 * Ordena un vector de enteros usando el algoritmo Gnome Sort.
 * @param v Vector de enteros
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int gnomeSortI(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int i = 0, tmp;
    while (i < n) 
	{
        if (i == 0 || v[i-1] <= v[i]) i++;
        else { tmp = v[i]; v[i] = v[i-1]; v[i-1] = tmp; i--; }
    }
    return EXITO;
}

/**
 * Ordena un vector de floats usando el algoritmo Gnome Sort.
 * @param v Vector de floats
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int gnomeSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int i = 0;
    float tmp;
    while (i < n) 
	{
        if (i == 0 || v[i-1] <= v[i]) i++;
        else { tmp = v[i]; v[i] = v[i-1]; v[i-1] = tmp; i--; }
    }
    return EXITO;
}

/**
 * Ordena un vector de enteros usando el algoritmo Comb Sort.
 * @param v Vector de enteros
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int combSortI(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int gap = n, i, swapped = 1, tmp;
    while (gap > 1 || swapped) 
	{
        if (gap > 1) gap = (gap * 10) / 13;
        swapped = 0;
        for (i = 0; i + gap < n; i++) 
		{
            if (v[i] > v[i+gap]) 
			{
                tmp = v[i]; v[i] = v[i+gap]; v[i+gap] = tmp;
                swapped = 1;
            }
        }
    }
    return EXITO;
}
/**
 * Ordena un vector de floats usando el algoritmo Comb Sort.
 * @param v Vector de floats
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int combSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int gap = n, i, swapped = 1;
    float tmp;
    while (gap > 1 || swapped) 
	{
        if (gap > 1) gap = (gap * 10) / 13;
        swapped = 0;
        for (i = 0; i + gap < n; i++) 
		{
            if (v[i] > v[i+gap]) 
			{
                tmp = v[i]; v[i] = v[i+gap]; v[i+gap] = tmp;
                swapped = 1;
            }
        }
    }
    return EXITO;
}

/**
 * Ordena un vector de enteros usando el algoritmo Odd-Even Sort.
 * @param v Vector de enteros
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int oddEvenSortI(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int sorted = 0, i, tmp;
    while (!sorted) 
	{
        sorted = 1;
        for (i = 1; i < n-1; i += 2) 
            if (v[i] > v[i+1]) 
                tmp = v[i]; v[i] = v[i+1]; v[i+1] = tmp; sorted = 0;
        for (i = 0; i < n-1; i += 2) 
            if (v[i] > v[i+1]) 
                tmp = v[i]; v[i] = v[i+1]; v[i+1] = tmp; sorted = 0;
    }
    return EXITO;
}
/**
 * Ordena un vector de floats usando el algoritmo Odd-Even Sort.
 * @param v Vector de floats
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int oddEvenSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int sorted = 0, i;
    float tmp;
    while (!sorted) 
	{
        sorted = 1;
        for (i = 1; i < n-1; i += 2) 
            if (v[i] > v[i+1]) 
                tmp = v[i]; v[i] = v[i+1]; v[i+1] = tmp; sorted = 0;
        for (i = 0; i < n-1; i += 2) 
            if (v[i] > v[i+1]) 
                tmp = v[i]; v[i] = v[i+1]; v[i+1] = tmp; sorted = 0;
    }
    return EXITO;
}

// --- BITONIC SORT AUXILIARES ---
static void bitonicMergeI(int *v, int low, int cnt, int dir) 
{
    if (cnt > 1) 
	{
        int k = cnt / 2, tmp;
        for (int i = low; i < low + k; i++) 
            if ((dir && v[i] > v[i+k]) || (!dir && v[i] < v[i+k]))
			{
				tmp = v[i]; 
				v[i] = v[i+k]; v[i+k] = tmp;
			}
                
        bitonicMergeI(v, low, k, dir);
        bitonicMergeI(v, low + k, k, dir);
    }
}
static void bitonicSortRecI(int *v, int low, int cnt, int dir) 
{
    if (cnt > 1) 
	{
        int k = cnt / 2;
        bitonicSortRecI(v, low, k, 1);
        bitonicSortRecI(v, low + k, k, 0);
        bitonicMergeI(v, low, cnt, dir);
    }
}
static void bitonicMergeF(float *v, int low, int cnt, int dir) 
{
    if (cnt > 1) 
	{
        int k = cnt / 2;
        float tmp;
        for (int i = low; i < low + k; i++) 
            if ((dir && v[i] > v[i+k]) || (!dir && v[i] < v[i+k])) 
			{
				tmp = v[i]; 
				v[i] = v[i+k]; v[i+k] = tmp;
			}
        bitonicMergeF(v, low, k, dir);
        bitonicMergeF(v, low + k, k, dir);
    }
}
static void bitonicSortRecF(float *v, int low, int cnt, int dir) 
{
    if (cnt > 1) 
	{
        int k = cnt / 2;
        bitonicSortRecF(v, low, k, 1);
        bitonicSortRecF(v, low + k, k, 0);
        bitonicMergeF(v, low, cnt, dir);
    }
}
/**
 * Ordena un vector de enteros usando el algoritmo Bitonic Sort.
 * @param v Vector de enteros
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int bitonicSortI(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    bitonicSortRecI(v, 0, n, 1);
    return EXITO;
}
/**
 * Ordena un vector de floats usando el algoritmo Bitonic Sort.
 * @param v Vector de floats
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int bitonicSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    bitonicSortRecF(v, 0, n, 1);
    return EXITO;
}

// --- PANCAKE SORT AUXILIARES ---
static void flipI(int *v, int i) 
{
    int start = 0, tmp;
    while (start < i) 
	{
        tmp = v[start]; v[start] = v[i]; v[i] = tmp;
        start++; i--;
    }
}
static int findMaxI(int *v, int n) 
{
    int mi = 0;
    for (int i = 1; i < n; i++) if (v[i] > v[mi]) mi = i;
    return mi;
}
static void flipF(float *v, int i) 
{
    int start = 0;
    float tmp;
    while (start < i) 
	{
        tmp = v[start]; v[start] = v[i]; v[i] = tmp;
        start++; i--;
    }
}
static int findMaxF(float *v, int n) 
{
    int mi = 0;
    for (int i = 1; i < n; i++) if (v[i] > v[mi]) mi = i;
    return mi;
}
/**
 * Ordena un vector de enteros usando el algoritmo Pancake Sort.
 * @param v Vector de enteros
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int pancakeSortI(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    for (int curr = n; curr > 1; curr--) 
	{
        int mi = findMaxI(v, curr);
        if (mi != curr-1) 
		{
            flipI(v, mi);
            flipI(v, curr-1);
        }
    }
    return EXITO;
}
/**
 * Ordena un vector de floats usando el algoritmo Pancake Sort.
 * @param v Vector de floats
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int pancakeSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    for (int curr = n; curr > 1; curr--) 
	{
        int mi = findMaxF(v, curr);
        if (mi != curr-1) 
		{
            flipF(v, mi);
            flipF(v, curr-1);
        }
    }
    return EXITO;
}

// --- STOOGE SORT AUXILIARES ---
static void stoogeSortRecI(int *v, int l, int h) 
{
    if (l >= h) return;
    int tmp;
    if (v[l] > v[h]) { tmp = v[l]; v[l] = v[h]; v[h] = tmp; }
    if (h - l + 1 > 2) 
	{
        int t = (h - l + 1) / 3;
        stoogeSortRecI(v, l, h-t);
        stoogeSortRecI(v, l+t, h);
        stoogeSortRecI(v, l, h-t);
    }
}
static void stoogeSortRecF(float *v, int l, int h) 
{
    if (l >= h) return;
    float tmp;
    if (v[l] > v[h]) { tmp = v[l]; v[l] = v[h]; v[h] = tmp; }
    if (h - l + 1 > 2) 
	{
        int t = (h - l + 1) / 3;
        stoogeSortRecF(v, l, h-t);
        stoogeSortRecF(v, l+t, h);
        stoogeSortRecF(v, l, h-t);
    }
}
/**
 * Ordena un vector de enteros usando el algoritmo Stooge Sort.
 * @param v Vector de enteros
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int stoogeSortI(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    stoogeSortRecI(v, 0, n-1);
    return EXITO;
}
/**
 * Ordena un vector de floats usando el algoritmo Stooge Sort.
 * @param v Vector de floats
 * @param n Tamaño del vector
 * @return EXITO, FALLO o SUPERFALLO
 */
int stoogeSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    stoogeSortRecF(v, 0, n-1);
    return EXITO;
}

/**
 * Ordena un vector de enteros usando el algoritmo Bogo Sort.
 */
int bogoSortI(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int is_sorted = 0, i, tmp;
    int intentos = 0, max_intentos = 1000000;
    while (!is_sorted && intentos < max_intentos) 
	{
        is_sorted = 1;
        for (i = 1; i < n; i++) if (v[i-1] > v[i]) { is_sorted = 0; break; }
        if (is_sorted) break;
        for (i = 0; i < n; i++) 
		{
            int j = rand() % n;
            tmp = v[i]; v[i] = v[j]; v[j] = tmp;
        }
        intentos++;
    }
    return is_sorted ? EXITO : SUPERFALLO;
}

/**
 * Ordena un vector de floats usando el algoritmo Bogo Sort.
 */
int bogoSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int is_sorted = 0, i;
    float tmp;
    int intentos = 0, max_intentos = 1000000;
    while (!is_sorted && intentos < max_intentos) 
	{
        is_sorted = 1;
        for (i = 1; i < n; i++) if (v[i-1] > v[i]) { is_sorted = 0; break; }
        if (is_sorted) break;
        for (i = 0; i < n; i++) 
		{
            int j = rand() % n;
            tmp = v[i]; v[i] = v[j]; v[j] = tmp;
        }
        intentos++;
    }
    return is_sorted ? EXITO : SUPERFALLO;
}

/**
 * Ordena un vector de enteros usando el algoritmo Sleep Sort (simulado, no real).
 */
int sleepSortI(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int *out = malloc(n * sizeof(int));
    if (!out) return SUPERFALLO;
    int i, j, min, idx;
    for (i = 0; i < n; i++) out[i] = v[i];
    for (i = 0; i < n; i++) 
	{
        min = 0;
        for (j = 1; j < n-i; j++) if (out[j] < out[min]) min = j;
        v[i] = out[min];
        for (idx = min; idx < n-i-1; idx++) out[idx] = out[idx+1];
    }
    free(out);
    return EXITO;
}

/**
 * Ordena un vector de floats usando el algoritmo Sleep Sort (simulado, no real).
 */
int sleepSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    float *out = malloc(n * sizeof(float));
    if (!out) return SUPERFALLO;
    int i, j, min, idx;
    for (i = 0; i < n; i++) out[i] = v[i];
    for (i = 0; i < n; i++) 
	{
        min = 0;
        for (j = 1; j < n-i; j++) if (out[j] < out[min]) min = j;
        v[i] = out[min];
        for (idx = min; idx < n-i-1; idx++) out[idx] = out[idx+1];
    }
    free(out);
    return EXITO;
}

/**
 * Ordena un vector de enteros usando el algoritmo Cycle Sort.
 */
int cycleSortI(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int writes = 0, i, item, pos, j, tmp;
    for (i = 0; i < n - 1; i++) 
	{
        item = v[i];
        pos = i;
        for (j = i + 1; j < n; j++) if (v[j] < item) pos++;
        if (pos == i) continue;
        while (item == v[pos]) pos++;
        if (pos != i) { tmp = v[pos]; v[pos] = item; item = tmp; writes++; }
        while (pos != i) 
		{
            pos = i;
            for (j = i + 1; j < n; j++) if (v[j] < item) pos++;
            while (item == v[pos]) pos++;
            if (item != v[pos]) { tmp = v[pos]; v[pos] = item; item = tmp; writes++; }
        }
    }
    return EXITO;
}

/**
 * Ordena un vector de floats usando el algoritmo Cycle Sort.
 */
int cycleSortF(float *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int writes = 0, i, pos, j;
    float item, tmp;
    for (i = 0; i < n - 1; i++) 
	{
        item = v[i];
        pos = i;
        for (j = i + 1; j < n; j++) if (v[j] < item) pos++;
        if (pos == i) continue;
        while (item == v[pos]) pos++;
        if (pos != i) { tmp = v[pos]; v[pos] = item; item = tmp; writes++; }
        while (pos != i) 
		{
            pos = i;
            for (j = i + 1; j < n; j++) if (v[j] < item) pos++;
            while (item == v[pos]) pos++;
            if (item != v[pos]) { tmp = v[pos]; v[pos] = item; item = tmp; writes++; }
        }
    }
    return EXITO;
}

/**
 * Ordena un vector de enteros usando el algoritmo Counting Sort.
 */
int countingSort(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int i, max = v[0], min = v[0];
    for (i = 1; i < n; i++) 
	{
        if (v[i] > max) max = v[i];
        if (v[i] < min) min = v[i];
    }
    int rango = max - min + 1;
    int *count = malloc(rango * sizeof(int));
    if (!count) return SUPERFALLO;
    for (i = 0; i < rango; i++) count[i] = 0;
    for (i = 0; i < n; i++) count[v[i] - min]++;
    int idx = 0;
    for (i = 0; i < rango; i++) while (count[i]-- > 0) v[idx++] = i + min;
    free(count);
    return EXITO;
}

/**
 * Ordena un vector de enteros usando el algoritmo Radix Sort.
 */
int radixSort(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int i, exp, max = v[0];
    for (i = 1; i < n; i++) if (v[i] > max) max = v[i];
    int *output = malloc(n * sizeof(int));
    if (!output) return SUPERFALLO;
    for (exp = 1; max / exp > 0; exp *= 10) 
	{
        int count[10] = {0};
        for (i = 0; i < n; i++) count[(v[i] / exp) % 10]++;
        for (i = 1; i < 10; i++) count[i] += count[i - 1];
        for (i = n - 1; i >= 0; i--) 
		{
            output[count[(v[i] / exp) % 10] - 1] = v[i];
            count[(v[i] / exp) % 10]--;
        }
        for (i = 0; i < n; i++) v[i] = output[i];
    }
    free(output);
    return EXITO;
}

/**
 * Ordena un vector de enteros usando el algoritmo Bucket Sort.
 */
int bucketSort(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int i, j, max = v[0], min = v[0];
    for (i = 1; i < n; i++) 
	{
        if (v[i] > max) max = v[i];
        if (v[i] < min) min = v[i];
    }
    int bucketCount = n;
    int bucketRange = (max - min + 1) / bucketCount + 1;
    int **buckets = malloc(bucketCount * sizeof(int*));
    int *bucketSizes = calloc(bucketCount, sizeof(int));
    if (!buckets || !bucketSizes) return SUPERFALLO;
    for (i = 0; i < bucketCount; i++) buckets[i] = malloc(n * sizeof(int));
    for (i = 0; i < n; i++) 
	{
        int idx = (v[i] - min) / bucketRange;
        buckets[idx][bucketSizes[idx]++] = v[i];
    }
    int idx = 0;
    for (i = 0; i < bucketCount; i++) 
	{
        if (bucketSizes[i] > 0) 
		{
            insertionSortI(buckets[i], bucketSizes[i]);
            for (j = 0; j < bucketSizes[i]; j++) v[idx++] = buckets[i][j];
        }
        free(buckets[i]);
    }
    free(buckets);
    free(bucketSizes);
    return EXITO;
}

/**
 * Ordena un vector de enteros usando el algoritmo Pigeonhole Sort.
 */
int pigeonholeSort(int *v, int n) 
{
    if (!v || n < 1) return FALLO;
    int i, min = v[0], max = v[0];
    for (i = 1; i < n; i++) 
	{
        if (v[i] > max) max = v[i];
        if (v[i] < min) min = v[i];
    }
    int size = max - min + 1;
    int *holes = calloc(size, sizeof(int));
    if (!holes) return SUPERFALLO;
    for (i = 0; i < n; i++) holes[v[i] - min]++;
    int idx = 0;
    for (i = 0; i < size; i++) while (holes[i]-- > 0) v[idx++] = i + min;
    free(holes);
    return EXITO;
}

/**
 * @brief Búsqueda lineal en un vector de enteros.
 * @param vector Vector de enteros donde buscar.
 * @param n Número de elementos del vector.
 * @param valorBuscado Valor a buscar.
 * @return Posición del valor encontrado, o -1 si no está o hay error.
 */
int linearSearch(const int *vector, int n, int valorBuscado) 
{
    if (!vector || n <= 0) return -1;
    for (int i = 0; i < n; i++) 
        if (vector[i] == valorBuscado) return i;
    return -1;
}

/**
 * @brief Búsqueda lineal en un vector de floats.
 * @param vector Vector de floats donde buscar.
 * @param n Número de elementos del vector.
 * @param valorBuscado Valor a buscar.
 * @return Posición del valor encontrado, o -1 si no está o hay error.
 */
int linearSearchF(const float *vector, int n, float valorBuscado) 
{
    if (!vector || n <= 0) return -1;
    for (int i = 0; i < n; i++)
        if (vector[i] == valorBuscado) return i;
    return -1;
}

// Función auxiliar para comprobar si un vector de enteros está ordenado ascendentemente
static int estaOrdenadoAscI(const int *vector, int n) 
{
    for (int i = 1; i < n; i++)
        if (vector[i] < vector[i-1]) return 0;
    return 1;
}

// Función auxiliar para comprobar si un vector de floats está ordenado ascendentemente
static int estaOrdenadoAscF(const float *vector, int n) 
{
    for (int i = 1; i < n; i++)
        if (vector[i] < vector[i-1]) return 0;
    return 1;
}

/**
 * @brief Búsqueda binaria en un vector de enteros ordenado ascendentemente.
 * @param vector Vector de enteros ordenado.
 * @param n Número de elementos del vector.
 * @param valorBuscado Valor a buscar.
 * @return Posición del valor encontrado, o -1 si no está o hay error.
 */
int binarySearch(const int *vector, int n, int valorBuscado) 
{
    if (!vector || n <= 0 || !estaOrdenadoAscI(vector, n)) return -1;
    int izq = 0, der = n - 1;
    while (izq <= der) 
	{
        int mid = izq + (der - izq) / 2;
        if (vector[mid] == valorBuscado) return mid;
        if (vector[mid] < valorBuscado) izq = mid + 1;
        else der = mid - 1;
    }
    return -1;
}

/**
 * @brief Búsqueda binaria en un vector de floats ordenado ascendentemente.
 * @param vector Vector de floats ordenado.
 * @param n Número de elementos del vector.
 * @param valorBuscado Valor a buscar.
 * @return Posición del valor encontrado, o -1 si no está o hay error.
 */
int binarySearchF(const float *vector, int n, float valorBuscado) 
{
    if (!vector || n <= 0 || !estaOrdenadoAscF(vector, n)) return -1;
    int izq = 0, der = n - 1;
    while (izq <= der) 
	{
        int mid = izq + (der - izq) / 2;
        if (vector[mid] == valorBuscado) return mid;
        if (vector[mid] < valorBuscado) izq = mid + 1;
        else der = mid - 1;
    }
    return -1;
}

/**
 * @brief Búsqueda ternaria en un vector de enteros ordenado ascendentemente.
 * @param vector Vector de enteros ordenado.
 * @param n Número de elementos del vector.
 * @param valorBuscado Valor a buscar.
 * @return Posición del valor encontrado, o -1 si no está o hay error.
 */
int ternarySearch(const int *vector, int n, int valorBuscado) 
{
    if (!vector || n <= 0 || !estaOrdenadoAscI(vector, n)) return -1;
    int izq = 0, der = n - 1;
    while (izq <= der) 
	{
        int tercio1 = izq + (der - izq) / 3;
        int tercio2 = der - (der - izq) / 3;
        if (vector[tercio1] == valorBuscado) return tercio1;
        if (vector[tercio2] == valorBuscado) return tercio2;
        if (valorBuscado < vector[tercio1]) der = tercio1 - 1;
        else if (valorBuscado > vector[tercio2]) izq = tercio2 + 1;
        else 
		{
            izq = tercio1 + 1;
            der = tercio2 - 1;
        }
    }
    return -1;
}

/**
 * @brief Búsqueda ternaria en un vector de floats ordenado ascendentemente.
 * @param vector Vector de floats ordenado.
 * @param n Número de elementos del vector.
 * @param valorBuscado Valor a buscar.
 * @return Posición del valor encontrado, o -1 si no está o hay error.
 */
int ternarySearchF(const float *vector, int n, float valorBuscado) 
{
    if (!vector || n <= 0 || !estaOrdenadoAscF(vector, n)) return -1;
    int izq = 0, der = n - 1;
    while (izq <= der) 
	{
        int tercio1 = izq + (der - izq) / 3;
        int tercio2 = der - (der - izq) / 3;
        if (vector[tercio1] == valorBuscado) return tercio1;
        if (vector[tercio2] == valorBuscado) return tercio2;
        if (valorBuscado < vector[tercio1]) der = tercio1 - 1;
        else if (valorBuscado > vector[tercio2]) izq = tercio2 + 1;
        else 
		{
            izq = tercio1 + 1;
            der = tercio2 - 1;
        }
    }
    return -1;
}

/**
 * @brief Búsqueda exponencial en un vector de enteros ordenado ascendentemente.
 * @param vector Vector de enteros ordenado.
 * @param n Número de elementos del vector.
 * @param valorBuscado Valor a buscar.
 * @return Posición del valor encontrado, o -1 si no está o hay error.
 */
int exponentialSearch(const int *vector, int n, int valorBuscado) 
{
    if (!vector || n <= 0 || !estaOrdenadoAscI(vector, n)) return -1;
    if (vector[0] == valorBuscado) return 0;
    int i = 1;
    while (i < n && vector[i] <= valorBuscado) i *= 2;
    int izq = i / 2, der = (i < n) ? i : n - 1;
    while (izq <= der) 
	{
        int mid = izq + (der - izq) / 2;
        if (vector[mid] == valorBuscado) return mid;
        if (vector[mid] < valorBuscado) izq = mid + 1;
        else der = mid - 1;
    }
    return -1;
}

/**
 * @brief Búsqueda exponencial en un vector de floats ordenado ascendentemente.
 * @param vector Vector de floats ordenado.
 * @param n Número de elementos del vector.
 * @param valorBuscado Valor a buscar.
 * @return Posición del valor encontrado, o -1 si no está o hay error.
 */
int exponentialSearchF(const float *vector, int n, float valorBuscado) 
{
    if (!vector || n <= 0 || !estaOrdenadoAscF(vector, n)) return -1;
    if (vector[0] == valorBuscado) return 0;
    int i = 1;
    while (i < n && vector[i] <= valorBuscado) i *= 2;
    int izq = i / 2, der = (i < n) ? i : n - 1;
    while (izq <= der) 
	{
        int mid = izq + (der - izq) / 2;
        if (vector[mid] == valorBuscado) return mid;
        if (vector[mid] < valorBuscado) izq = mid + 1;
        else der = mid - 1;
    }
    return -1;
}

/**
 * @brief Búsqueda por saltos (Jump Search) en un vector de enteros ordenado ascendentemente.
 * @param vector Vector de enteros ordenado.
 * @param n Número de elementos del vector.
 * @param valorBuscado Valor a buscar.
 * @return Posición del valor encontrado, o -1 si no está o hay error.
 */
int jumpSearch(const int *vector, int n, int valorBuscado) 
{
    if (!vector || n <= 0 || !estaOrdenadoAscI(vector, n)) return -1;
    int salto = (int)sqrt(n);
    int prev = 0;
    while (prev < n && vector[(salto < n ? salto : n) - 1] < valorBuscado) 
	{
        prev = salto;
        salto += (int)sqrt(n);
        if (prev >= n) return -1;
    }
    for (int i = prev; i < salto && i < n; i++) 
        if (vector[i] == valorBuscado) return i;
    return -1;
}

/**
 * @brief Búsqueda por saltos (Jump Search) en un vector de floats ordenado ascendentemente.
 * @param vector Vector de floats ordenado.
 * @param n Número de elementos del vector.
 * @param valorBuscado Valor a buscar.
 * @return Posición del valor encontrado, o -1 si no está o hay error.
 */
int jumpSearchF(const float *vector, int n, float valorBuscado) 
{
    if (!vector || n <= 0 || !estaOrdenadoAscF(vector, n)) return -1;
    int salto = (int)sqrt(n);
    int prev = 0;
    while (prev < n && vector[(salto < n ? salto : n) - 1] < valorBuscado) 
	{
        prev = salto;
        salto += (int)sqrt(n);
        if (prev >= n) return -1;
    }
    for (int i = prev; i < salto && i < n; i++)
        if (vector[i] == valorBuscado) return i;
    return -1;
}

/**
 * @brief Búsqueda de Fibonacci en un vector de enteros ordenado ascendentemente.
 * @param vector Vector de enteros ordenado.
 * @param n Número de elementos del vector.
 * @param valorBuscado Valor a buscar.
 * @return Posición del valor encontrado, o -1 si no está o hay error.
 */
int fibonacciSearch(const int *vector, int n, int valorBuscado) 
{
    if (!vector || n <= 0 || !estaOrdenadoAscI(vector, n)) return -1;
    int fibMMm2 = 0;
    int fibMMm1 = 1;
    int fibM = fibMMm2 + fibMMm1;
    while (fibM < n) 
	{
        fibMMm2 = fibMMm1;
        fibMMm1 = fibM;
        fibM = fibMMm2 + fibMMm1;
    }
    int offset = -1;
    while (fibM > 1) 
	{
        int i = (offset + fibMMm2 < n - 1) ? offset + fibMMm2 : n - 1;
        if (vector[i] < valorBuscado) 
		{
            fibM = fibMMm1;
            fibMMm1 = fibMMm2;
            fibMMm2 = fibM - fibMMm1;
            offset = i;
        } else if (vector[i] > valorBuscado) 
		{
            fibM = fibMMm2;
            fibMMm1 = fibMMm1 - fibMMm2;
            fibMMm2 = fibM - fibMMm1;
        } else return i;
    }
    if (fibMMm1 && offset + 1 < n && vector[offset + 1] == valorBuscado) return offset + 1;
    return -1;
}

/**
 * @brief Búsqueda de Fibonacci en un vector de floats ordenado ascendentemente.
 * @param vector Vector de floats ordenado.
 * @param n Número de elementos del vector.
 * @param valorBuscado Valor a buscar.
 * @return Posición del valor encontrado, o -1 si no está o hay error.
 */
int fibonacciSearchF(const float *vector, int n, float valorBuscado) 
{
    if (!vector || n <= 0 || !estaOrdenadoAscF(vector, n)) return -1;
    int fibMMm2 = 0;
    int fibMMm1 = 1;
    int fibM = fibMMm2 + fibMMm1;
    while (fibM < n) 
	{
        fibMMm2 = fibMMm1;
        fibMMm1 = fibM;
        fibM = fibMMm2 + fibMMm1;
    }
    int offset = -1;
    while (fibM > 1) 
	{
        int i = (offset + fibMMm2 < n - 1) ? offset + fibMMm2 : n - 1;
        if (vector[i] < valorBuscado) 
		{
            fibM = fibMMm1;
            fibMMm1 = fibMMm2;
            fibMMm2 = fibM - fibMMm1;
            offset = i;
        } else if (vector[i] > valorBuscado) 
		{
            fibM = fibMMm2;
            fibMMm1 = fibMMm1 - fibMMm2;
            fibMMm2 = fibM - fibMMm1;
        } else
            return i;
    }
    if (fibMMm1 && offset + 1 < n && vector[offset + 1] == valorBuscado) return offset + 1;
    return -1;
}


/**
 * Genera una baraja estándar de 52 cartas (1-13 de cada palo).
 * @return Puntero a array de 52 cartas (debe liberarse con free).
 */
carta* generarBaraja(void) 
{
    carta *mazo = malloc(52 * sizeof(carta));
    if (!mazo) return NULL;
    int idx = 0;
    for (int p = 0; p < 4; p++)
    {
        for (int v = 1; v <= 13; v++) 
        {
            mazo[idx].valor = v;
            mazo[idx].palo = (palo)p;
            idx++;
        }
    }
    return mazo;
}

/**
 * Baraja aleatoriamente un mazo de cartas.
 * @param mazo Array de cartas.
 * @param numCartas Número de cartas en el mazo.
 * @return EXITO o FALLO.
 */
int shuffle(carta *mazo, int numCartas) 
{
    if (!mazo || numCartas <= 0) return FALLO;
    srand((unsigned)time(NULL));
    for (int i = numCartas-1; i > 0; i--) 
    {
        int j = rand() % (i+1);
        carta tmp = mazo[i];
        mazo[i] = mazo[j];
        mazo[j] = tmp;
    }
    return EXITO;
}

/**
 * Reparte cartas a jugadores desde un mazo barajado.
 * @param mazo Array de cartas (se baraja dentro).
 * @param jugadores Array de jugadores.
 * @param numJugadores Número de jugadores.
 * @param cartasPorJugador Número de cartas a repartir a cada jugador.
 * @return Puntero a juego creado dinámicamente, o NULL si error.
 */
juego* repartir(carta *mazo, jugador *jugadores, int numJugadores, int cartasPorJugador) 
{
    if (!mazo || !jugadores || numJugadores <= 0 || cartasPorJugador <= 0) return NULL;
    if (shuffle(mazo, 52) != EXITO) return NULL;
    juego *j = malloc(sizeof(juego));
    if (!j) return NULL;
    j->jugadores = malloc(numJugadores * sizeof(jugador));
    if (!j->jugadores) { free(j); return NULL; }
    j->numJugadores = numJugadores;
    int idx = 0;
    for (int i = 0; i < numJugadores; i++) 
    {
        j->jugadores[i] = jugadores[i];
        j->jugadores[i].mano.cartas = malloc(cartasPorJugador * sizeof(carta));
        j->jugadores[i].mano.numCartas = cartasPorJugador;
        for (int k = 0; k < cartasPorJugador; k++)
            j->jugadores[i].mano.cartas[k] = mazo[idx++];
    }
    return j;
}

/**
 * Roba una carta aleatoria de un mazo y la elimina del array.
 * @param mazo Puntero a mano (mazo).
 * @return Carta robada, o carta con valor 0 si error.
 */
carta robarCarta(mano *mazo) {
    carta vacia = {0, desconocido};
    if (!mazo || mazo->numCartas <= 0 || !mazo->cartas) return vacia;
    srand((unsigned)time(NULL));
    int idx = rand() % mazo->numCartas;
    carta c = mazo->cartas[idx];
    for (int i = idx; i < mazo->numCartas-1; i++) mazo->cartas[i] = mazo->cartas[i+1];
    mazo->numCartas--;
    return c;
}

/**
 * Saca una carta concreta de un mazo.
 * @param mazo Puntero a mano (mazo).
 * @param valor Valor de la carta.
 * @param palo Palo de la carta.
 * @return Carta encontrada, o carta con valor 0 si error.
 */
carta sacarCarta(mano *mazo, int valor, palo palo) 
{
    carta vacia = {0, desconocido};
    if (!mazo || mazo->numCartas <= 0 || !mazo->cartas) return vacia;
    for (int i = 0; i < mazo->numCartas; i++) 
    {
        if (mazo->cartas[i].valor == valor && mazo->cartas[i].palo == palo) 
        {
            carta c = mazo->cartas[i];
            for (int j = i; j < mazo->numCartas-1; j++)
                mazo->cartas[j] = mazo->cartas[j+1];
            mazo->numCartas--;
            return c;
        }
    }
    return vacia;
}

/**
 * Añade una carta a un mazo.
 * @param mazo Puntero a mano (mazo).
 * @param c Carta a añadir.
 * @return EXITO o FALLO.
 */
int cogerCarta(mano *mazo, carta c) 
{
    if (!mazo || !mazo->cartas || mazo->numCartas < 0) return FALLO;
    carta *nuevo = realloc(mazo->cartas, (mazo->numCartas+1) * sizeof(carta));
    if (!nuevo) return FALLO;
    mazo->cartas = nuevo;
    mazo->cartas[mazo->numCartas] = c;
    mazo->numCartas++;
    return EXITO;
}

static const char* nombreValorCarta(int valor) 
{
    switch (valor) 
    {
        case 1: return "as";
        case 11: return "sota";
        case 12: return "reina";
        case 13: return "rey";
        default: 
        {
            static char buf[3];
            snprintf(buf, sizeof(buf), "%d", valor);
            return buf;
        }
    }
}

static const char* nombrePaloCarta(palo p) 
{
    switch (p) 
    {
        case picas: return "picas";
        case treboles: return "tréboles";
        case corazones: return "corazones";
        case diamantes: return "diamantes";
        default: return "desconocido";
    }
}

/**
 * Muestra una carta en formato "valor de palo" (ej: "rey de picas").
 * @param c Carta a mostrar.
 */
void mostrarCarta(carta c) {
    printf("%s de %s", nombreValorCarta(c.valor), nombrePaloCarta(c.palo));
}

/**
 * Muestra el nombre del jugador y sus cartas en formato "valor de palo".
 * @param j Jugador.
 */
void mostrarMazo(jugador j) 
{
    printf("%s: ", j.nombre ? j.nombre : "Jugador");
    for (int i = 0; i < j.mano.numCartas; i++) 
    {
        printf("[");
        mostrarCarta(j.mano.cartas[i]);
        printf("] ");
    }
    NUEVA_LINEA; NUEVA_LINEA;
}

/**
 * Inicializa el diccionario
 * @param dict (tipoDiccionario*): puntero al diccionario a inicializar
 */
void initDictionary(tipoDiccionario* dict) 
{
    if (dict == NULL) return;
    dict->size = 0;
    dict->capacity = 10;
    dict->entries = (tipoElementoDiccionario*) malloc(10 * sizeof(tipoElementoDiccionario));
}

/**
 * Libera toda la memoria asociada al diccionario
 * @param dict (tipoDiccionario*): puntero al diccionario a liberar
 */
void freeDictionary(tipoDiccionario* dict) 
{
    if (dict == NULL) return;
    for (int i = 0; i < dict->size; i++) 
    {
        free(dict->entries[i].clave);
        free(dict->entries[i].valor);
    }
    free(dict->entries);
    dict->entries = NULL;
    dict->size = 0;
    dict->capacity = 0;
}

/**
 * Aumenta la capacidad interna del diccionario dinámicamente
 * @param dict (tipoDiccionario*): puntero al diccionario
 * @return TRUE si se amplió, FALSE si hubo error
 */
static boolean resizeDictionary(tipoDiccionario* dict) 
{
    int newCapacity = dict->capacity * 2;
    tipoElementoDiccionario* newEntries = (tipoElementoDiccionario*)realloc(dict->entries, newCapacity * sizeof(tipoElementoDiccionario));
    if (newEntries == NULL) return FALSE;

    dict->entries = newEntries;
    dict->capacity = newCapacity;
    return TRUE;
}

/**
 * Añade o reemplaza una entrada
 * @param dict (tipoDiccionario*): puntero al diccionario
 * @param clave (tipoKey): clave
 * @param valor (tipoValor): valor
 * @return TRUE si se añadió o reemplazó correctamente, FALSE si error
 */
boolean addEntry(tipoDiccionario* dict, tipoKey clave, tipoValor valor)
{
    if (dict == NULL || clave == NULL || valor == NULL) return FALSE;

    for (int i = 0; i < dict->size; i++) 
    {
        if (strcmp(dict->entries[i].clave, clave) == 0) 
        {
            free(dict->entries[i].valor);
            dict->entries[i].valor = strdup(valor);
            return TRUE;
        }
    }

    if (dict->size >= dict->capacity && !resizeDictionary(dict))
        return FALSE;

    dict->entries[dict->size].clave = strdup(clave);
    dict->entries[dict->size].valor = strdup(valor);
    dict->size++;
    return TRUE;
}

/**
 * Añade una entrada solo si no existe la clave
 * @param dict (tipoDiccionario*): puntero al diccionario
 * @param clave (tipoKey): clave
 * @param valor (tipoValor): valor
 * @return TRUE si se añadió, FALSE si ya existía o error
 */
boolean addEntryIfNotExists(tipoDiccionario* dict, tipoKey clave, tipoValor valor) 
{
    if (dict == NULL || clave == NULL || valor == NULL) return FALSE;

    for (int i = 0; i < dict->size; i++)
        if (strcmp(dict->entries[i].clave, clave) == 0)
            return FALSE;

    return addEntry(dict, clave, valor);
}

/**
 * Elimina una entrada por su clave
 * @param dict (tipoDiccionario*): puntero al diccionario
 * @param clave (tipoKey): clave a eliminar
 * @return TRUE si se eliminó, FALSE si no se encontró
 */
boolean removeEntry(tipoDiccionario* dict, tipoKey clave) 
{
    if (dict == NULL || clave == NULL) return FALSE;

    for (int i = 0; i < dict->size; i++) 
    {
        if (strcmp(dict->entries[i].clave, clave) == 0) 
        {
            free(dict->entries[i].clave);
            free(dict->entries[i].valor);
            dict->entries[i] = dict->entries[dict->size - 1];
            dict->size--;
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * Obtiene el valor asociado a una clave
 * @param dict (tipoDiccionario*): puntero al diccionario
 * @param clave (tipoKey): clave buscada
 * @return tipoValor si se encontró, NULL si no
 */
tipoValor getValue(tipoDiccionario* dict, tipoKey clave) 
{
    if (dict == NULL || clave == NULL) return NULL;

    for (int i = 0; i < dict->size; i++)
        if (strcmp(dict->entries[i].clave, clave) == 0)
            return dict->entries[i].valor;
    return NULL;
}

/**
 * Devuelve un array con todos los valores (debe liberarse con free())
 * @param dict (tipoDiccionario*): diccionario en uso
 * @param count (int*): cantidad de valores devueltos
 * @return array dinámico de tipoValor, o NULL si error
 */
tipoValor* getValues(tipoDiccionario* dict, int* count) 
{
    if (dict == NULL || count == NULL) return NULL;

    tipoValor* values = (tipoValor*)malloc(dict->size * sizeof(tipoValor));
    if (values == NULL) return NULL;

    for (int i = 0; i < dict->size; i++)
        values[i] = strdup(dict->entries[i].valor);

    *count = dict->size;
    return values;
}

/**
 * Devuelve un array con todas las claves (debe liberarse con free())
 * @param dict (tipoDiccionario*): diccionario en uso
 * @param count (int*): cantidad de claves devueltas
 * @return array dinámico de tipoKey, o NULL si error
 */
tipoKey* getKeys(tipoDiccionario* dict, int* count) 
{
    if (dict == NULL || count == NULL) return NULL;

    tipoKey* keys = (tipoKey*)malloc(dict->size * sizeof(tipoKey));
    if (keys == NULL) return NULL;

    for (int i = 0; i < dict->size; i++)
        keys[i] = strdup(dict->entries[i].clave);

    *count = dict->size;
    return keys;
}



/**
 * @brief Inicializa una lista circular doblemente enlazada con saltos.
 * @param lst Puntero a la lista a inicializar.
 */
void inicializarListaSalto(tipoListaSalto *lst) 
{
    lst->cabecera = (nodoSalto*)malloc(sizeof(nodoSalto));
    lst->cabecera->info = 0; // nodo cabecera vacío
    lst->cabecera->sig = lst->cabecera;
    lst->cabecera->ant = lst->cabecera;
    lst->cabecera->numSaltos = 0;
    lst->cabecera->saltos = NULL;
    lst->numElementos = 0;
    lst->annadirPpio = annadirPpioSalto;
    lst->annadirFin = annadirFinSalto;
    lst->annadirEnLugar = annadirEnLugarSalto;
    lst->borrarPpio = borrarPpioSalto;
    lst->borrarFin = borrarFinSalto;
    lst->borrarValor = borrarValorSalto;
    lst->modificarValor = modificarValorSalto;
    lst->vaciarLista = vaciarListaSalto;
    lst->mostrarLista = mostrarListaSalto;
}

/**
 * @brief Libera todos los saltos de un nodo.
 * @param n Puntero al nodo.
 */
static void liberarSaltosNodo(nodoSalto *n) 
{
    if (n->saltos) free(n->saltos);
    n->saltos = NULL;
    n->numSaltos = 0;
}

/**
 * @brief Recalcula los saltos de toda la lista.
 * @param lst Puntero a la lista.
 */
static void recalcularSaltos(tipoListaSalto *lst) 
{
    if (lst->numElementos == 0) return;
    int n = lst->numElementos;
    nodoSalto *actual = lst->cabecera->sig;
    for (int i = 0; i < n; ++i, actual = actual->sig) 
    {
        liberarSaltosNodo(actual);
        int maxSaltos = 0, salto = 2;
        while (salto < (n+1)/2) { maxSaltos++; salto *= 2; }
        if (maxSaltos == 0) continue;
        actual->saltos = (nodoSalto**)malloc(sizeof(nodoSalto*) * maxSaltos);
        actual->numSaltos = maxSaltos;
        salto = 2;
        for (int j = 0; j < maxSaltos; ++j) 
        {
            nodoSalto *dest = actual;
            for (int k = 0; k < salto; ++k) dest = dest->sig;
            actual->saltos[j] = dest;
            salto *= 2;
        }
    }
}

/**
 * @brief Añade un nodo al principio de la lista.
 * @param lst Puntero a la lista.
 * @param valor Valor a insertar.
 * @return 0 si éxito, -1 si error.
 */
int annadirPpioSalto(tipoListaSalto *lst, int valor) 
{
    nodoSalto *nuevo = (nodoSalto*)malloc(sizeof(nodoSalto));
    if (!nuevo) return -1;
    nuevo->info = valor;
    nuevo->numSaltos = 0;
    nuevo->saltos = NULL;
    nodoSalto *primero = lst->cabecera->sig;
    nuevo->sig = primero;
    nuevo->ant = lst->cabecera;
    lst->cabecera->sig = nuevo;
    primero->ant = nuevo;
    lst->numElementos++;
    recalcularSaltos(lst);
    return 0;
}

/**
 * @brief Añade un nodo al final de la lista.
 * @param lst Puntero a la lista.
 * @param valor Valor a insertar.
 * @return 0 si éxito, -1 si error.
 */
int annadirFinSalto(tipoListaSalto *lst, int valor) 
{
    nodoSalto *nuevo = (nodoSalto*)malloc(sizeof(nodoSalto));
    if (!nuevo) return -1;
    nuevo->info = valor;
    nuevo->numSaltos = 0;
    nuevo->saltos = NULL;
    nodoSalto *ultimo = lst->cabecera->ant;
    nuevo->sig = lst->cabecera;
    nuevo->ant = ultimo;
    ultimo->sig = nuevo;
    lst->cabecera->ant = nuevo;
    lst->numElementos++;
    recalcularSaltos(lst);
    return 0;
}

/**
 * @brief Busca el nodo en la posición pos (1-indexado) usando saltos para la ruta más corta.
 * @param lst Puntero a la lista.
 * @param pos Posición destino (1-indexado).
 * @return Puntero al nodo en la posición pos, o NULL si fuera de rango.
 */
static nodoSalto* buscarNodoPorSaltos(tipoListaSalto *lst, int pos) 
{
    if (pos < 1 || pos > lst->numElementos) return NULL;
    nodoSalto *actual = lst->cabecera->sig;
    int idx = 1;
    while (idx < pos) 
    {
        int salto = 0, mejor = 1;
        // Buscar el mayor salto que no se pase
        for (int j = actual->numSaltos-1; j >= 0; --j) 
        {
            int destino = idx + (1 << (j+1));
            if (destino <= pos) 
            {
                salto = 1 << (j+1);
                actual = actual->saltos[j];
                idx += salto;
                mejor = 0;
                break;
            }
        }
        if (mejor) { actual = actual->sig; idx++; }
    }
    return actual;
}

/**
 * @brief Añade un nodo en la posición pos (1-indexado) usando saltos para la ruta más corta.
 * @param lst Puntero a la lista.
 * @param pos Posición donde insertar (1-indexado).
 * @param valor Valor a insertar.
 * @return 0 si éxito, -1 si error.
 */
int annadirEnLugarSalto(tipoListaSalto *lst, int pos, int valor) 
{
    if (pos < 1 || pos > lst->numElementos+1) return -1;
    if (pos == 1) return annadirPpioSalto(lst, valor);
    if (pos == lst->numElementos+1) return annadirFinSalto(lst, valor);
    nodoSalto *dest = buscarNodoPorSaltos(lst, pos);
    if (!dest) return -1;
    nodoSalto *nuevo = (nodoSalto*)malloc(sizeof(nodoSalto));
    if (!nuevo) return -1;
    nuevo->info = valor;
    nuevo->numSaltos = 0;
    nuevo->saltos = NULL;
    nodoSalto *ant = dest->ant;
    ant->sig = nuevo;
    nuevo->ant = ant;
    nuevo->sig = dest;
    dest->ant = nuevo;
    lst->numElementos++;
    recalcularSaltos(lst);
    return 0;
}

/**
 * @brief Borra el primer nodo de la lista.
 * @param lst Puntero a la lista.
 * @return 0 si éxito, -1 si error.
 */
int borrarPpioSalto(tipoListaSalto *lst) 
{
    if (lst->numElementos == 0) return -1;
    nodoSalto *primero = lst->cabecera->sig;
    lst->cabecera->sig = primero->sig;
    primero->sig->ant = lst->cabecera;
    liberarSaltosNodo(primero);
    free(primero);
    lst->numElementos--;
    recalcularSaltos(lst);
    return 0;
}

/**
 * @brief Borra el último nodo de la lista.
 * @param lst Puntero a la lista.
 * @return 0 si éxito, -1 si error.
 */
int borrarFinSalto(tipoListaSalto *lst) 
{
    if (lst->numElementos == 0) return -1;
    nodoSalto *ultimo = lst->cabecera->ant;
    ultimo->ant->sig = lst->cabecera;
    lst->cabecera->ant = ultimo->ant;
    liberarSaltosNodo(ultimo);
    free(ultimo);
    lst->numElementos--;
    recalcularSaltos(lst);
    return 0;
}

/**
 * @brief Borra el primer nodo cuyo valor sea igual a 'valor'.
 * @param lst Puntero a la lista.
 * @param valor Valor a borrar.
 * @return 0 si éxito, -1 si no encontrado.
 */
int borrarValorSalto(tipoListaSalto *lst, int valor) 
{
    if (lst->numElementos == 0) return -1;
    nodoSalto *actual = lst->cabecera->sig;
    for (int i = 0; i < lst->numElementos; ++i, actual = actual->sig) 
    {
        if (actual->info == valor) 
        {
            actual->ant->sig = actual->sig;
            actual->sig->ant = actual->ant;
            liberarSaltosNodo(actual);
            free(actual);
            lst->numElementos--;
            recalcularSaltos(lst);
            return 0;
        }
    }
    return -1;
}

/**
 * @brief Modifica el primer nodo cuyo valor sea igual a 'valorAnt' por 'valorNuevo'.
 * @param lst Puntero a la lista.
 * @param valorAnt Valor a buscar.
 * @param valorNuevo Valor nuevo.
 * @return 0 si éxito, -1 si no encontrado.
 */
int modificarValorSalto(tipoListaSalto *lst, int valorAnt, int valorNuevo) 
{
    if (lst->numElementos == 0) return -1;
    nodoSalto *actual = lst->cabecera->sig;
    for (int i = 0; i < lst->numElementos; ++i, actual = actual->sig) 
    {
        if (actual->info == valorAnt) 
        {
            actual->info = valorNuevo;
            return 0;
        }
    }
    return -1;
}

/**
 * @brief Vacía la lista, liberando toda la memoria.
 * @param lst Puntero a la lista.
 * @return 0 si éxito, -1 si ya estaba vacía.
 */
int vaciarListaSalto(tipoListaSalto *lst) 
{
    if (lst->numElementos == 0) return -1;
    nodoSalto *actual = lst->cabecera->sig;
    for (int i = 0; i < lst->numElementos; ++i) 
    {
        nodoSalto *sig = actual->sig;
        liberarSaltosNodo(actual);
        free(actual);
        actual = sig;
    }
    lst->cabecera->sig = lst->cabecera;
    lst->cabecera->ant = lst->cabecera;
    lst->numElementos = 0;
    return 0;
}

/**
 * @brief Muestra la lista por pantalla, indicando los saltos de cada nodo.
 * @param lst Puntero a la lista.
 */
void mostrarListaSalto(tipoListaSalto *lst) 
{
    printf("[Lista circular doblemente enlazada con saltos] (%d elementos):\n", lst->numElementos);
    if (lst->numElementos == 0) 
    {
        printf("(vacía)\n");
        return;
    }
    nodoSalto *actual = lst->cabecera->sig;
    for (int i = 1; i <= lst->numElementos; ++i, actual = actual->sig) 
    {
        printf("Nodo %d: %d | Saltos: ", i, actual->info);
        for (int j = 0; j < actual->numSaltos; ++j) 
        {
            nodoSalto *dest = actual->saltos[j];
            nodoSalto *tmp = lst->cabecera->sig;
            int idx = 1;
            while (tmp != dest && idx <= lst->numElementos) { tmp = tmp->sig; idx++; }
            if (tmp == dest) printf("%d ", idx);
        }
        printf("\n");
    }
}



/**
 * @brief Inicializa una lista enlazada simple de enteros sin centinela y sin repetidos.
 * @param lst Puntero a la lista a inicializar.
 */
void inicializarListaSet(tipoListaSet *lst) 
{
    lst->primero = NULL;
    lst->numElementos = 0;
    lst->annadirPpio = annadirPpioSet;
    lst->annadirFin = annadirFinSet;
    lst->annadirEnLugar = annadirEnLugarSet;
    lst->borrarPpio = borrarPpioSet;
    lst->borrarFin = borrarFinSet;
    lst->borrarValor = borrarValorSet;
    lst->vaciarLista = vaciarListaSet;
    lst->mostrarLista = mostrarListaSet;
}

/**
 * @brief Añade un valor al principio de la lista si no existe ya.
 * @param lst Puntero a la lista.
 * @param valor Valor a insertar.
 * @return 0 si éxito, -1 si ya existe o error de memoria.
 */
int annadirPpioSet(tipoListaSet *lst, int valor) 
{
    nodoSet *actual = lst->primero;
    while (actual) 
    {
        if (actual->info == valor) return -1;
        actual = actual->sig;
    }
    nodoSet *nuevo = (nodoSet*)malloc(sizeof(nodoSet));
    if (!nuevo) return -1;
    nuevo->info = valor;
    nuevo->sig = lst->primero;
    lst->primero = nuevo;
    lst->numElementos++;
    return 0;
}

/**
 * @brief Añade un valor al final de la lista si no existe ya.
 * @param lst Puntero a la lista.
 * @param valor Valor a insertar.
 * @return 0 si éxito, -1 si ya existe o error de memoria.
 */
int annadirFinSet(tipoListaSet *lst, int valor) 
{
    nodoSet *actual = lst->primero;
    while (actual) 
    {
        if (actual->info == valor) return -1;
        if (!actual->sig) break;
        actual = actual->sig;
    }
    nodoSet *nuevo = (nodoSet*)malloc(sizeof(nodoSet));
    if (!nuevo) return -1;
    nuevo->info = valor;
    nuevo->sig = NULL;
    if (!lst->primero) lst->primero = nuevo;
    else actual->sig = nuevo;
    lst->numElementos++;
    return 0;
}

/**
 * @brief Añade un valor en la posición pos (1-indexado) si no existe ya. Si pos > numElementos+1, lo añade al final.
 * @param lst Puntero a la lista.
 * @param pos Posición donde insertar (1-indexado).
 * @param valor Valor a insertar.
 * @return 0 si éxito, -1 si ya existe o error de memoria.
 */
int annadirEnLugarSet(tipoListaSet *lst, int pos, int valor) 
{
    if (pos <= 1) return annadirPpioSet(lst, valor);
    nodoSet *actual = lst->primero;
    int idx = 1;
    while (actual) 
    {
        if (actual->info == valor) return -1;
        if (idx == pos-1) break;
        if (!actual->sig) break;
        actual = actual->sig;
        idx++;
    }
    nodoSet *nuevo = (nodoSet*)malloc(sizeof(nodoSet));
    if (!nuevo) return -1;
    nuevo->info = valor;
    if (!actual)
     {
        nuevo->sig = NULL;
        lst->primero = nuevo;
    } else 
    {
        nuevo->sig = actual->sig;
        actual->sig = nuevo;
    }
    lst->numElementos++;
    return 0;
}

/**
 * @brief Borra el primer nodo de la lista.
 * @param lst Puntero a la lista.
 * @return 0 si éxito, -1 si vacía.
 */
int borrarPpioSet(tipoListaSet *lst) 
{
    if (!lst->primero) return -1;
    nodoSet *tmp = lst->primero;
    lst->primero = tmp->sig;
    free(tmp);
    lst->numElementos--;
    return 0;
}

/**
 * @brief Borra el último nodo de la lista.
 * @param lst Puntero a la lista.
 * @return 0 si éxito, -1 si vacía.
 */
int borrarFinSet(tipoListaSet *lst) 
{
    if (!lst->primero) return -1;
    if (!lst->primero->sig) 
    {
        free(lst->primero);
        lst->primero = NULL;
        lst->numElementos--;
        return 0;
    }
    nodoSet *actual = lst->primero;
    while (actual->sig && actual->sig->sig) actual = actual->sig;
    free(actual->sig);
    actual->sig = NULL;
    lst->numElementos--;
    return 0;
}

/**
 * @brief Borra el primer nodo cuyo valor sea igual a 'valor'.
 * @param lst Puntero a la lista.
 * @param valor Valor a borrar.
 * @return 0 si éxito, -1 si no encontrado.
 */
int borrarValorSet(tipoListaSet *lst, int valor) 
{
    nodoSet *actual = lst->primero, *ant = NULL;
    while (actual) 
    {
        if (actual->info == valor) 
        {
            if (ant) ant->sig = actual->sig;
            else lst->primero = actual->sig;
            free(actual);
            lst->numElementos--;
            return 0;
        }
        ant = actual;
        actual = actual->sig;
    }
    return -1;
}

/**
 * @brief Vacía la lista, liberando toda la memoria.
 * @param lst Puntero a la lista.
 * @return 0 si éxito, -1 si ya estaba vacía.
 */
int vaciarListaSet(tipoListaSet *lst) 
{
    if (!lst->primero) return -1;
    nodoSet *actual = lst->primero;
    while (actual) 
    {
        nodoSet *sig = actual->sig;
        free(actual);
        actual = sig;
    }
    lst->primero = NULL;
    lst->numElementos = 0;
    return 0;
}

/**
 * @brief Muestra la lista por pantalla.
 * @param lst Puntero a la lista.
 */
void mostrarListaSet(tipoListaSet *lst) 
{
    printf("[Lista enlazada simple tipo set] (%d elementos): ", lst->numElementos);
    nodoSet *actual = lst->primero;
    while (actual) 
    {
        printf("%d ", actual->info);
        actual = actual->sig;
    }
    printf("\n");
}





/**
 * @brief Crea un nuevo objeto gantt vacío con el nombre dado.
 * @param nombreProyecto Nombre del proyecto.
 * @return Puntero al objeto gantt creado (debe liberarse manualmente).
 */
gantt* crearGantt(string nombreProyecto) 
{
    gantt *g = (gantt*)malloc(sizeof(gantt));
    if (!g) return NULL;
    g->tareas = NULL;
    g->numTareas = 0;
    g->caminoCritico = NULL;
    g->numCaminoCritico = 0;
    g->nombreProyecto = strdup(nombreProyecto);
    return g;
}

static boolean detectarCiclo(int v, boolean **matriz, boolean *visitado, boolean *enPila, int numTareas) 
{
    if (!visitado[v]) 
    {
        visitado[v] = TRUE;
        enPila[v] = TRUE;
        for (int i = 0; i < numTareas; i++)
            if (matriz[v][i])
                if (!visitado[i] && detectarCiclo(i, matriz, visitado, enPila, numTareas)) return TRUE;
                else if (enPila[i]) return TRUE;
    }
    enPila[v] = FALSE;
    return FALSE;
}

/**
 * @brief Verifica si un diagrama de Gantt no tiene ciclos en sus dependencias.
 * @param g Puntero al objeto gantt a comprobar.
 * @return TRUE si el diagrama es válido (sin ciclos), FALSE si tiene ciclos.
 */
boolean comprobarGanttValido(gantt *g) 
{
    if (!g || g->numTareas == 0) return TRUE;
    
    boolean **matriz = (boolean **)malloc(g->numTareas * sizeof(boolean *));
    if (!matriz) return FALSE;
    
    for (int i = 0; i < g->numTareas; i++) 
    {
        matriz[i] = (boolean *)calloc(g->numTareas, sizeof(boolean));
        if (!matriz[i]) 
        {
            for (int j = 0; j < i; j++) free(matriz[j]);
            free(matriz);
            return FALSE;
        }
    }
    
    for (int i = 0; i < g->numTareas; i++) 
    {
        tarea *t = &g->tareas[i];
        for (int j = 0; j < t->numDependencias; j++) 
        {
            int depId = t->dependencias[j];
            
            int depIndex = -1;
            for (int k = 0; k < g->numTareas; k++) 
            {
                if (g->tareas[k].id == depId) 
                {
                    depIndex = k;
                    break;
                }
            }
            
            if (depIndex != -1) matriz[i][depIndex] = TRUE;
        }
    }
    
    boolean *visitado = (boolean *)calloc(g->numTareas, sizeof(boolean));
    boolean *enPila = (boolean *)calloc(g->numTareas, sizeof(boolean));
    boolean tieneCiclo = FALSE;
    
    if (!visitado || !enPila) 
    {
        for (int i = 0; i < g->numTareas; i++) free(matriz[i]);
        free(matriz);
        if (visitado) free(visitado);
        if (enPila) free(enPila);
        return FALSE;
    }
    
    for (int i = 0; i < g->numTareas; i++) 
    {
        if (!visitado[i] && detectarCiclo(i, matriz, visitado, enPila, g->numTareas)) 
        {
            tieneCiclo = TRUE;
            break;
        }
    }
    
    for (int i = 0; i < g->numTareas; i++) free(matriz[i]);
    free(matriz);
    free(visitado);
    free(enPila);
    
    return !tieneCiclo;
}

/**
 * @brief Calcula el tiempo de inicio más temprano para cada tarea.
 * @param g Puntero al objeto gantt.
 * @return Vector con los tiempos de inicio más tempranos para cada tarea.
 */
int* calcularTiemposInicioTempranos(gantt *g) 
{
    if (!g || g->numTareas == 0) return NULL;
    
    int *tiemposInicio = (int *)calloc(g->numTareas, sizeof(int));
    if (!tiemposInicio) return NULL;
    
    boolean *procesado = (boolean *)calloc(g->numTareas, sizeof(boolean));
    if (!procesado) 
    {
        free(tiemposInicio);
        return NULL;
    }
    
    boolean todosCompletados = FALSE;
    
    while (!todosCompletados) 
    {
        todosCompletados = TRUE;
        
        for (int i = 0; i < g->numTareas; i++) 
        {
            if (procesado[i]) continue;
            
            tarea *t = &g->tareas[i];
            
            if (t->numDependencias == 0) 
            {
                tiemposInicio[i] = t->tiempoInicio;
                procesado[i] = TRUE;
                continue;
            }
            
            boolean todasDependenciasProcesadas = TRUE;
            int maxTiempoFin = 0;
            
            for (int j = 0; j < t->numDependencias; j++) 
            {
                int depId = t->dependencias[j];
                int depIndex = -1;
                
                for (int k = 0; k < g->numTareas; k++) 
                {
                    if (g->tareas[k].id == depId) 
                    {
                        depIndex = k;
                        break;
                    }
                }
                
                if (depIndex == -1 || !procesado[depIndex]) 
                {
                    todasDependenciasProcesadas = FALSE;
                    break;
                }
                
                int tiempoFin = tiemposInicio[depIndex] + g->tareas[depIndex].duracion;
                if (tiempoFin > maxTiempoFin) maxTiempoFin = tiempoFin;
            }
            
            if (todasDependenciasProcesadas) 
            {
                tiemposInicio[i] = (maxTiempoFin > t->tiempoInicio) ? maxTiempoFin : t->tiempoInicio;
                procesado[i] = TRUE;
            } else todosCompletados = FALSE;
        }
    }
    
    free(procesado);
    return tiemposInicio;
}

/**
 * @brief Elabora el camino crítico del diagrama de Gantt.
 * @param g Puntero al objeto gantt.
 * @return EXITO si se pudo elaborar el camino crítico, FALLO o SUPERFALLO en caso contrario.
 */
int elaborarCaminoCritico(gantt *g) 
{
    if (!g || g->numTareas == 0) return FALLO;
    
    if (!comprobarGanttValido(g)) return SUPERFALLO;
    
    int *tiemposInicio = calcularTiemposInicioTempranos(g);
    if (!tiemposInicio) return FALLO;
    
    int *tiemposFin = (int *)malloc(g->numTareas * sizeof(int));
    if (!tiemposFin) 
    {
        free(tiemposInicio);
        return FALLO;
    }
    
    for (int i = 0; i < g->numTareas; i++) tiemposFin[i] = tiemposInicio[i] + g->tareas[i].duracion;
    
    int tiempoFinProyecto = 0;
    for (int i = 0; i < g->numTareas; i++)
        if (tiemposFin[i] > tiempoFinProyecto) tiempoFinProyecto = tiemposFin[i];
    
    int *tiemposInicioTardios = (int *)malloc(g->numTareas * sizeof(int));
    int *holguras = (int *)malloc(g->numTareas * sizeof(int));
    
    if (!tiemposInicioTardios || !holguras) 
    {
        free(tiemposInicio);
        free(tiemposFin);
        if (tiemposInicioTardios) free(tiemposInicioTardios);
        if (holguras) free(holguras);
        return FALLO;
    }
    
    for (int i = 0; i < g->numTareas; i++) tiemposInicioTardios[i] = tiempoFinProyecto;
    
    boolean **matrizInversa = (boolean **)malloc(g->numTareas * sizeof(boolean *));
    if (!matrizInversa) 
    {
        free(tiemposInicio);
        free(tiemposFin);
        free(tiemposInicioTardios);
        free(holguras);
        return FALLO;
    }
    
    for (int i = 0; i < g->numTareas; i++) 
    {
        matrizInversa[i] = (boolean *)calloc(g->numTareas, sizeof(boolean));
        if (!matrizInversa[i]) 
        {
            for (int j = 0; j < i; j++) free(matrizInversa[j]);
            free(matrizInversa);
            free(tiemposInicio);
            free(tiemposFin);
            free(tiemposInicioTardios);
            free(holguras);
            return FALLO;
        }
    }
    
    for (int i = 0; i < g->numTareas; i++) 
    {
        tarea *t = &g->tareas[i];
        for (int j = 0; j < t->numDependencias; j++) 
        {
            int depId = t->dependencias[j];
            
            int depIndex = -1;
            for (int k = 0; k < g->numTareas; k++) 
            {
                if (g->tareas[k].id == depId) 
                {
                    depIndex = k;
                    break;
                }
            }
            
            if (depIndex != -1) matrizInversa[depIndex][i] = TRUE;
        }
    }
    
    boolean *procesado = (boolean *)calloc(g->numTareas, sizeof(boolean));
    if (!procesado) 
    {
        for (int i = 0; i < g->numTareas; i++) free(matrizInversa[i]);
        free(matrizInversa);
        free(tiemposInicio);
        free(tiemposFin);
        free(tiemposInicioTardios);
        free(holguras);
        return FALLO;
    }
    
    boolean todosCompletados = FALSE;
    
    while (!todosCompletados) 
    {
        todosCompletados = TRUE;
        
        for (int i = 0; i < g->numTareas; i++) 
        {
            if (procesado[i]) continue;
            
            boolean todosSucesoresProcesados = TRUE;
            int minTiempoInicio = tiempoFinProyecto;
            boolean tieneSucesores = FALSE;
            
            for (int j = 0; j < g->numTareas; j++)
            {
                if (matrizInversa[i][j])
                {
                    tieneSucesores = TRUE;
                    if (!procesado[j]) 
                    {
                        todosSucesoresProcesados = FALSE;
                        break;
                    }
                    
                    int tiempoInicioTardio = tiemposInicioTardios[j] - g->tareas[i].duracion;
                    if (tiempoInicioTardio < minTiempoInicio) minTiempoInicio = tiempoInicioTardio;
                }
            }
            
            if (!tieneSucesores) 
            {
                tiemposInicioTardios[i] = tiempoFinProyecto - g->tareas[i].duracion;
                procesado[i] = TRUE;
                continue;
            }
            
            if (todosSucesoresProcesados) 
            {
                tiemposInicioTardios[i] = minTiempoInicio;
                procesado[i] = TRUE;
            } else 
            {
                todosCompletados = FALSE;
            }
        }
    }
    
    for (int i = 0; i < g->numTareas; i++)
        holguras[i] = tiemposInicioTardios[i] - tiemposInicio[i];
    
    int numTareasCriticas = 0;
    for (int i = 0; i < g->numTareas; i++)
        if (holguras[i] == 0) numTareasCriticas++;
    
    if (g->caminoCritico) free(g->caminoCritico);
    
    g->caminoCritico = (int *)malloc(numTareasCriticas * sizeof(int));
    if (!g->caminoCritico) 
    {
        for (int i = 0; i < g->numTareas; i++) free(matrizInversa[i]);
        free(matrizInversa);
        free(tiemposInicio);
        free(tiemposFin);
        free(tiemposInicioTardios);
        free(holguras);
        free(procesado);
        return FALLO;
    }
    
    int index = 0;
    for (int i = 0; i < g->numTareas; i++)
        if (holguras[i] == 0) g->caminoCritico[index++] = g->tareas[i].id;
    g->numCaminoCritico = numTareasCriticas;
    
    for (int i = 0; i < numTareasCriticas - 1; i++) 
    {
        for (int j = 0; j < numTareasCriticas - i - 1; j++) 
        {
            int idA = g->caminoCritico[j];
            int idB = g->caminoCritico[j+1];
            
            int indexA = -1, indexB = -1;
            for (int k = 0; k < g->numTareas; k++) 
            {
                if (g->tareas[k].id == idA) indexA = k;
                if (g->tareas[k].id == idB) indexB = k;
            }
            
            if (indexA != -1 && indexB != -1 && tiemposInicio[indexA] > tiemposInicio[indexB]) 
            {
                int temp = g->caminoCritico[j];
                g->caminoCritico[j] = g->caminoCritico[j+1];
                g->caminoCritico[j+1] = temp;
            }
        }
    }
    
    for (int i = 0; i < g->numTareas; i++)
        free(matrizInversa[i]);
    free(matrizInversa);
    free(tiemposInicio);
    free(tiemposFin);
    free(tiemposInicioTardios);
    free(holguras);
    free(procesado);
    
    return EXITO;
}

/**
 * @brief Añade una tarea al diagrama de Gantt si no crea ciclos.
 * @param g Puntero al objeto gantt.
 * @param id Identificador único de la tarea.
 * @param nombre Nombre de la tarea.
 * @param duracion Duración de la tarea en unidades de tiempo.
 * @param dependencias Array con los IDs de las tareas de las que depende.
 * @param numDependencias Número de dependencias.
 * @param tiempoInicio Tiempo de inicio mínimo de la tarea.
 * @return EXITO si se pudo añadir la tarea, FALLO o SUPERFALLO en caso contrario.
 */
int annadirTarea(gantt *g, int id, string nombre, int duracion, int *dependencias, int numDependencias, int tiempoInicio) 
{
    if (!g) return SUPERFALLO;
    
    for (int i = 0; i < g->numTareas; i++)
        if (g->tareas[i].id == id) return FALLO;
    
    tarea *nuevasTareas = (tarea *)realloc(g->tareas, (g->numTareas + 1) * sizeof(tarea));
    if (!nuevasTareas) return FALLO;
    
    g->tareas = nuevasTareas;
    tarea *nuevaTarea = &g->tareas[g->numTareas];
    
    nuevaTarea->id = id;
    nuevaTarea->nombre = strdup(nombre);
    if (!nuevaTarea->nombre) return FALLO;
    
    nuevaTarea->duracion = duracion;
    nuevaTarea->tiempoInicio = tiempoInicio;
    
    // Copiar dependencias
    if (numDependencias > 0) 
    {
        nuevaTarea->dependencias = (int *)malloc(numDependencias * sizeof(int));
        if (!nuevaTarea->dependencias) 
        {
            free(nuevaTarea->nombre);
            return FALLO;
        }
        memcpy(nuevaTarea->dependencias, dependencias, numDependencias * sizeof(int));
        nuevaTarea->numDependencias = numDependencias;
    } else 
    {
        nuevaTarea->dependencias = NULL;
        nuevaTarea->numDependencias = 0;
    }
    g->numTareas++;
    
    if (!comprobarGanttValido(g)) 
    {
        g->numTareas--;
        free(nuevaTarea->nombre);
        if (nuevaTarea->dependencias)
            free(nuevaTarea->dependencias);
        return SUPERFALLO;
    }
    
    return EXITO;
}

/**
 * @brief Pinta el diagrama de Gantt en la consola.
 * @param g Puntero al objeto gantt.
 */
void pintarDiagrama(gantt *g) 
{
    if (!g || g->numTareas == 0) return;
    
    int *tiemposInicio = calcularTiemposInicioTempranos(g);
    if (!tiemposInicio) return;
    
    int tiempoFinProyecto = 0;
    for (int i = 0; i < g->numTareas; i++) 
    {
        int tiempoFin = tiemposInicio[i] + g->tareas[i].duracion;
        if (tiempoFin > tiempoFinProyecto) tiempoFinProyecto = tiempoFin;
    }
    printf("\nDiagrama de Gantt de %s\n\n", g->nombreProyecto);
    
    for (int i = 0; i < g->numTareas; i++) 
    {
        tarea *t = &g->tareas[i];
        printf("%-10s: |", t->nombre);
        for (int j = 0; j < tiemposInicio[i]; j++) printf(" ");
        for (int j = 0; j < t->duracion; j++) printf("#");
        for (int j = tiemposInicio[i] + t->duracion; j < tiempoFinProyecto; j++) printf(" ");
        printf("|\n");
    }
    
    free(tiemposInicio);
}
/**
 * @brief Estima el esfuerzo en horas para un proyecto software usando el modelo de puntos de caso de uso (UCP).
 *
 * El usuario debe responder a una serie de preguntas sobre casos de uso, actores y factores técnicos y de entorno.
 * El resultado es una estimación de horas totales basada en la fórmula:
 *   Horas = UCP * 27.493
 * donde UCP es el total de puntos de caso de uso ajustados.
 */
void estimarEsfuerzo(void) 
{
    int casosSimples, casosMedios, casosComplejos;
    int actoresSimples, actoresMedios, actoresComplejos;
    int factoresTecnicos[13];
    int factoresEntorno[8];
    const char* nombresFactoresTecnicos[13] = 
    {
        "Sistemas distribuidos", "Rendimiento", "Eficiencia de usuario final", "Procesamiento interno complejo",
        "Reusabilidad", "Facilidad de instalacion", "Facilidad de uso", "Portabilidad", "Facilidad de cambio",
        "Concurrencia", "Seguridad", "Acceso directo a terceras partes", "Entrenamiento especial del usuario"
    };
    const char* nombresFactoresEntorno[8] = 
    {
        "Familiaridad con UML", "Trabajadores a tiempo parcial", "Capacidad de los analistas",
        "Experiencia en los entornos de desarrollo", "Experiencia en orientación a objetos", "Motivación",
        "Dificultad del lenguaje de programacion", "Estabilidad de los requisitos"
    };
    int i;
    NUEVA_LINEA;
    printString("--- Estimación de esfuerzo (UCP) ---\n\n");
    NUEVA_LINEA;
    casosSimples = leerInt(0, "Introduce el número de casos de uso simples: ");
    casosMedios = leerInt(0, "Introduce el número de casos de uso medios: ");
    casosComplejos = leerInt(0, "Introduce el número de casos de uso complejos: ");
    NUEVA_LINEA;
    actoresSimples = leerInt(0, "Introduce el número de actores simples: ");
    actoresMedios = leerInt(0, "Introduce el número de actores medios: ");
    actoresComplejos = leerInt(0, "Introduce el número de actores complejos: ");
    NUEVA_LINEA;
    printString("Puntúa de 0 a 5 los siguientes factores de complejidad técnica:\n");
    for (i = 0; i < 13; i++) 
    {
        printf("%2d. %-40s: ", i+1, nombresFactoresTecnicos[i]);
        factoresTecnicos[i] = leerInt(0, "");
        if (factoresTecnicos[i] < 0) factoresTecnicos[i] = 0;
        if (factoresTecnicos[i] > 5) factoresTecnicos[i] = 5;
    }
    NUEVA_LINEA;
    printString("Puntúa de 0 a 5 los siguientes factores de complejidad del entorno:\n");
    for (i = 0; i < 8; i++) 
    {
        printf("%2d. %-40s: ", i+1, nombresFactoresEntorno[i]);
        factoresEntorno[i] = leerInt(0, "");
        if (factoresEntorno[i] < 0) factoresEntorno[i] = 0;
        if (factoresEntorno[i] > 5) factoresEntorno[i] = 5;
    }
    NUEVA_LINEA;
    int UUCW = casosSimples*5 + casosMedios*10 + casosComplejos*15;
    int UAW = actoresSimples*1 + actoresMedios*2 + actoresComplejos*3;
    double TF = 0.0;
    double pesosTecnicos[13] = {2, 1, 1, 1, 1, 0.5, 0.5, 2, 1, 1, 1, 1, 1};
    for (i = 0; i < 13; i++)
        TF += factoresTecnicos[i] * pesosTecnicos[i];
    double TCF = 0.6 + (0.01 * TF);
    double EF = 0.0;
    double pesosEntorno[8] = {1.5, -1, 0.5, 1, 1, 2, -1, -1};
    for (i = 0; i < 8; i++)
        EF += factoresEntorno[i] * pesosEntorno[i];
    double ECF = 1.4 + (-0.03 * EF);
    double UCP = (UUCW + UAW) * TCF * ECF;
    double horas = UCP * HORAS_POR_UCP;
    NUEVA_LINEA;
    printf("\nPuntos de caso de uso (UCP): %.2f\n", UCP);
    printf("Horas estimadas totales: %.2f\n", horas);
    NUEVA_LINEA;
}



/**
 * @brief Encripta una palabra utilizando un código corrector de errores.
 * 
 * Multiplica la palabra por la matriz generadora G para obtener la palabra codificada.
 * 
 * @param p Palabra a encriptar (vector de bits)
 * @param c Código corrector a utilizar
 * @return Palabra encriptada (vector de bits)
 */
palabra encriptar(palabra p, codigo c) 
{
    if (!p || !c.G || c.n <= 0 || c.m <= 0) return NULL;
    
    palabra resultado = (bit_t*)malloc(c.n * sizeof(bit_t));
    if (!resultado) return NULL;
    
    for (int i = 0; i < c.n; i++) resultado[i] = __0;
    
    for (int i = 0; i < c.n; i++) 
        for (int j = 0; j < c.m; j++) 
            if (p[j] == __1 && c.G[j][i] == __1) resultado[i] = resultado[i] == __1 ? __0 : __1;
    
    return resultado;
}

/**
 * @brief Desencripta una palabra utilizando un código corrector de errores.
 * 
 * Utiliza la matriz de paridad H para detectar y corregir errores, y luego
 * extrae los bits de información original.
 * 
 * @param p Palabra encriptada a desencriptar
 * @param c Código corrector utilizado
 * @return Palabra desencriptada (vector de bits de información)
 */
palabra desencriptar(palabra p, codigo c) 
{
    if (!p || !c.H || !c.G || c.n <= 0 || c.m <= 0) return NULL;
    
    palabra s = sindrome(p, c);
    if (!s) return NULL;
    
    int hayError = 0;
    for (int i = 0; i < c.n - c.m; i++)
        if (s[i] == __1) hayError = 1;
    
    palabra corregido = (bit_t*)malloc(c.n * sizeof(bit_t));
    if (!corregido) 
    {
        free(s);
        return NULL;
    }
    
    for (int i = 0; i < c.n; i++) corregido[i] = p[i];
    
    if (hayError) 
    {
        int posicionCorreccion = -1;
        for (int j = 0; j < c.n; j++) 
        {
            boolean coincide = TRUE;
            for (int i = 0; i < c.n - c.m; i++)
                if (c.H[i][j] != s[i]) coincide = FALSE;
            
            if (coincide) 
            {
                posicionCorreccion = j;
                break;
            }
        }
        
        if (posicionCorreccion >= 0 && posicionCorreccion < c.n)
            corregido[posicionCorreccion] = corregido[posicionCorreccion] == __1 ? __0 : __1;
        
    }
    
    palabra resultado = (bit_t*)malloc(c.m * sizeof(bit_t));
    if (!resultado) 
    {
        free(s);
        free(corregido);
        return NULL;
    }
    
    int* posicionesInfo = (int*)malloc(c.m * sizeof(int));
    int idxInfo = 0;
    
    for (int i = 1; i <= c.n; i++)
        if ((i & (i - 1)) != 0) posicionesInfo[idxInfo++] = i - 1;
    
    for (int i = 0; i < c.m; i++) resultado[i] = corregido[posicionesInfo[i]];
    
    free(posicionesInfo);
    
    
    free(s);
    free(corregido);
    return resultado;
}

/**
 * @brief Calcula el síndrome de una palabra codificada.
 * 
 * El síndrome se calcula multiplicando la palabra por la matriz de paridad H transpuesta.
 * Si el síndrome es cero, no hay errores. Si no, indica la posición del error.
 * 
 * @param p Palabra codificada
 * @param c Código corrector utilizado
 * @return Vector síndrome (NULL si hay error)
 */
palabra sindrome(palabra p, codigo c) 
{
    if (!p || !c.H || c.n <= 0) return NULL;
    
    int numFilasH = c.n - c.m;
    palabra s = (bit_t*)malloc(numFilasH * sizeof(bit_t));
    if (!s) return NULL;
    
    for (int i = 0; i < numFilasH; i++) s[i] = __0;
    
    for (int i = 0; i < numFilasH; i++) 
    {
        int producto = 0;
        for (int j = 0; j < c.n; j++)
            if (p[j] == __1 && c.H[i][j] == __1) producto ^= 1;
        s[i] = producto;
    }
    return s;
}

/**
 * @brief Genera una matriz generadora G en forma estándar [I|A].
 * 
 * @param k Número de filas (dimensión del espacio de mensajes)
 * @param n Longitud del código (dimensión del espacio de palabras)
 * @return Código con la matriz G generada
 */
codigo generarG_estandar(int k, int n) 
{
    codigo c;
    c.m = k;
    c.n = n;
    c.s = 0;
    c.t = 0;
    c.d = 0;
    
    if (k <= 0 || n <= k) 
    {
        c.G = NULL;
        c.H = NULL;
        return c;
    }
    
    c.G = (bit_t**)malloc(k * sizeof(bit_t*));
    if (!c.G) 
    {
        c.H = NULL;
        return c;
    }
    
    for (int i = 0; i < k; i++) 
    {
        c.G[i] = (bit_t*)malloc(n * sizeof(bit_t));
        if (!c.G[i]) 
        {
            for (int j = 0; j < i; j++) free(c.G[j]);
            free(c.G);
            c.G = NULL;
            c.H = NULL;
            return c;
        }
        
        for (int j = 0; j < n; j++) c.G[i][j] = __0;
        if (i < k) c.G[i][i] = __1;
    }
    
    srand(time(NULL));
    for (int i = 0; i < k; i++)
        for (int j = k; j < n; j++)
            c.G[i][j] = (rand() % 2) ? __1 : __0;
    
    G2H_estandar(&c);
    
    calcularD(&c);
    
    return c;
}

/**
 * @brief Calcula el peso de una palabra (número de unos).
 * 
 * @param p Palabra a analizar
 * @return Peso de la palabra (número de bits a 1)
 */
int peso(palabra p) 
{
    if (!p) return 0;
    
    int longitud = 0;
    while (p[longitud] == __0 || p[longitud] == __1) longitud++;
    
    int contador = 0;
    for (int i = 0; i < longitud; i++)
        if (p[i] == __1) contador++;
    
    return contador;
}

/**
 * @brief Normaliza la matriz generadora G a forma estándar [I|A].
 * 
 * Utiliza operaciones elementales de filas para transformar G.
 * 
 * @param c Puntero al código a normalizar
 * @return Puntero al código normalizado o NULL si hay error
 */
void *normalizarG(codigo* c) 
{
    if (!c || !c->G || c->m <= 0 || c->n <= 0) return NULL;
    
    for (int i = 0; i < c->m; i++) 
    {
        if (c->G[i][i] != __1) 
        {
            int encontrado = 0;
            for (int j = i + 1; j < c->m; j++) 
            {
                if (c->G[j][i] == __1) 
                {
                    bit_t* temp = c->G[i];
                    c->G[i] = c->G[j];
                    c->G[j] = temp;
                    encontrado = 1;
                    break;
                }
            }
            
            if (!encontrado) return NULL;
        }
        
        for (int j = 0; j < c->m; j++)
            if (j != i && c->G[j][i] == __1)
                for (int k = i; k < c->n; k++)
                    c->G[j][k] = (c->G[j][k] == c->G[i][k]) ? __0 : __1; 
    }
    
    return c;
}

/**
 * @brief Genera la matriz de paridad H a partir de G en forma estándar.
 * 
 * Si G = [I|A], entonces H = [A^T|I]
 * 
 * @param c Puntero al código con G ya definida
 * @return EXITO o FALLO
 */
int H2G_estandar(codigo* c) 
{
    if (!c || !c->H || c->n <= 0 || c->m <= 0) return FALLO;
    
    if (c->G) 
    {
        for (int i = 0; i < c->m; i++) free(c->G[i]);
        free(c->G);
    }
    
    int n_menos_k = c->n - c->m;
    
    c->G = (bit_t**)malloc(c->m * sizeof(bit_t*));
    if (!c->G) return FALLO;
    
    for (int i = 0; i < c->m; i++) 
    {
        c->G[i] = (bit_t*)malloc(c->n * sizeof(bit_t));
        if (!c->G[i]) 
        {
            for (int j = 0; j < i; j++) free(c->G[j]);
            free(c->G);
            c->G = NULL;
            return FALLO;
        }
        
        for (int j = 0; j < c->m; j++) c->G[i][j] = (i == j) ? __1 : __0;
        for (int j = c->m; j < c->n; j++) c->G[i][j] = c->H[j - c->m][i];
    }
    
    return EXITO;
}

/**
 * @brief Genera la matriz de paridad H a partir de G en forma estándar.
 * 
 * Si G = [I|A], entonces H = [A^T|I]
 * 
 * @param c Puntero al código con G ya definida
 * @return EXITO o FALLO
 */
int G2H_estandar(codigo* c) 
{
    if (!c || !c->G || c->n <= 0 || c->m <= 0) return FALLO;
    
    for (int i = 0; i < c->m; i++) 
    {
        for (int j = 0; j < c->m; j++) 
        {
            if ((i == j && c->G[i][j] != __1) || (i != j && c->G[i][j] != __0)) 
            {
                if (!normalizarG(c)) return FALLO;
                break;
            }
        }
    }
    
    // Liberar H si existe
    if (c->H) 
    {
        int n_menos_k = c->n - c->m;
        for (int i = 0; i < n_menos_k; i++) free(c->H[i]);
        free(c->H);
    }
    
    int n_menos_k = c->n - c->m;
    
    c->H = (bit_t**)malloc(n_menos_k * sizeof(bit_t*));
    if (!c->H) return FALLO;
    
    for (int i = 0; i < n_menos_k; i++) 
    {
        c->H[i] = (bit_t*)malloc(c->n * sizeof(bit_t));
        if (!c->H[i]) 
        {
            for (int j = 0; j < i; j++) free(c->H[j]);
            free(c->H);
            c->H = NULL;
            return FALLO;
        }
        
        for (int j = 0; j < c->m; j++) c->H[i][j] = c->G[j][c->m + i];
        for (int j = c->m; j < c->n; j++)
            c->H[i][j] = (j - c->m == i) ? __1 : __0;
    }
    
    return EXITO;
}

/**
 * @brief Calcula el parámetro s (número de bits de información).
 * 
 * @param c Puntero al código
 * @return EXITO o FALLO
 */
int calcularS(codigo* c) 
{
    if (!c) return FALLO;
    c->s = c->m;
    return EXITO;
}

/**
 * @brief Calcula el parámetro t (número de errores corregibles).
 * 
 * t = ⌊(d-1)/2⌋ donde d es la distancia mínima del código.
 * 
 * @param c Puntero al código
 * @return EXITO o FALLO
 */
int calcularT(codigo* c) 
{
    if (!c) return FALLO;
    if (c->d == 0)
        if (calcularD(c) == FALLO) return FALLO;
    c->t = (c->d - 1) / 2;
    return EXITO;
}

/**
 * @brief Calcula los parámetros n y m del código.
 * 
 * n es la longitud de las palabras del código.
 * m es la dimensión del espacio de mensajes.
 * 
 * @param c Puntero al código
 * @return EXITO o FALLO
 */
int calcularNyM(codigo* c) 
{
    if (!c || !c->G) return FALLO;
    
    int filas = 0;
    while (c->G[filas]) filas++;
    
    int columnas = 0;
    if (filas > 0)
        while (c->G[0][columnas] == __0 || c->G[0][columnas] == __1) columnas++;
    
    if (filas == 0 || columnas == 0) return FALLO;
    
    c->m = filas;
    c->n = columnas;
    
    return EXITO;
}

/**
 * @brief Calcula la distancia mínima del código.
 * 
 * La distancia mínima es el peso mínimo de cualquier palabra no nula del código.
 * 
 * @param c Puntero al código
 * @return EXITO o FALLO
 */
int calcularD(codigo* c) 
{
    if (!c || !c->G || c->m <= 0 || c->n <= 0) return FALLO;
    
    int minPeso = c->n + 1;
    
    for (int i = 0; i < c->m; i++) 
    {
        int pesoFila = 0;
        for (int j = 0; j < c->n; j++) if (c->G[i][j] == __1) pesoFila++;
        if (pesoFila > 0 && pesoFila < minPeso) minPeso = pesoFila;
    }
    
    for (int i = 0; i < c->m - 1; i++) 
    {
        for (int j = i + 1; j < c->m; j++) 
        {
            int pesoSuma = 0;
            for (int k = 0; k < c->n; k++) 
            {
                if ((c->G[i][k] == __1 && c->G[j][k] == __0) || 
                    (c->G[i][k] == __0 && c->G[j][k] == __1))
                    pesoSuma++;
                }
            if (pesoSuma > 0 && pesoSuma < minPeso) minPeso = pesoSuma;
        }
    }
    
    c->d = minPeso;
    return EXITO;
}

/**
 * @brief Genera un código a partir de una matriz generadora inicializada.
 * 
 * @param b Matriz generadora inicial
 * @return Código generado
 */
codigo generarCodigoInicializado(bit_t** b) 
{
    codigo c;
    c.G = NULL;
    c.H = NULL;
    c.s = 0;
    c.t = 0;
    c.n = 0;
    c.m = 0;
    c.d = 0;
    
    if (!b) return c;
    
    int filas = 0;
    while (b[filas] != NULL) filas++;
    
    int columnas = 0;
    if (filas > 0) 
        while (columnas < 8 && (b[0][columnas] == __0 || b[0][columnas] == __1)) columnas++;
    
    if (filas == 0 || columnas == 0) return c;
    
    c.G = (bit_t**)malloc(filas * sizeof(bit_t*));
    if (!c.G) return c;
    
    for (int i = 0; i < filas; i++) 
    {
        c.G[i] = (bit_t*)malloc(columnas * sizeof(bit_t));
        if (!c.G[i]) 
        {
            for (int j = 0; j < i; j++) free(c.G[j]);
            free(c.G);
            c.G = NULL;
            return c;
        }
        
        for (int j = 0; j < columnas; j++) c.G[i][j] = b[i][j];
    }
    
    c.m = filas;
    c.n = columnas;
    
    int n_menos_k = c.n - c.m;
    
    c.H = (bit_t**)malloc(n_menos_k * sizeof(bit_t*));
    if (c.H) 
    {
        for (int i = 0; i < n_menos_k; i++) 
        {
            c.H[i] = (bit_t*)malloc(c.n * sizeof(bit_t));
            if (!c.H[i]) 
            {
                for (int j = 0; j < i; j++) free(c.H[j]);
                free(c.H);
                c.H = NULL;
                break;
            }
            for (int j = 0; j < c.n; j++) c.H[i][j] = __0;
        }
        
        if (c.H) 
        {
            int esSistematica = 1;
            for (int i = 0; i < c.m; i++) 
            {
                for (int j = 0; j < c.m; j++) 
                {
                    if ((i == j && c.G[i][j] != __1) || (i != j && c.G[i][j] != __0)) 
                    {
                        esSistematica = 0;
                        break;
                    }
                }
                if (!esSistematica) break;
            }
            
            if (esSistematica) {
                for (int i = 0; i < c.m; i++) 
                    for (int j = 0; j < n_menos_k; j++) c.H[j][i] = c.G[i][c.m + j];
                
                for (int i = 0; i < n_menos_k; i++) c.H[i][c.m + i] = __1;
            } else 
            {
                srand(time(NULL));
                for (int i = 0; i < n_menos_k; i++) 
                    for (int j = 0; j < c.n; j++) c.H[i][j] = (rand() % 2) ? __1 : __0;
                
                for (int iter = 0; iter < 10; iter++) 
                {
                    for (int i = 0; i < c.m; i++) 
                    {
                        for (int j = 0; j < n_menos_k; j++) 
                        {
                            int producto = 0;
                            for (int k = 0; k < c.n; k++) 
                            {
                                if (c.G[i][k] == __1 && c.H[j][k] == __1)
                                    producto = producto == 1 ? 0 : 1;
                                }
                            if (producto == 1) c.H[j][i] = c.H[j][i] == __1 ? __0 : __1;
                        }
                    }
                }
            }
        }
    }
    
    calcularS(&c);
    calcularD(&c);
    calcularT(&c);
    
    return c;
}
/**
 * @brief Genera un código de Hamming de parámetro r.
 * 
 * Un código de Hamming tiene n = 2^r - 1, k = 2^r - r - 1, d = 3.
 * 
 * @param r Parámetro del código de Hamming
 * @return Código de Hamming generado
 */
codigo generarHamming(int r) 
{
    codigo c;
    c.G = NULL;
    c.H = NULL;
    c.s = 0;
    c.t = 0;
    c.n = 0;
    c.m = 0;
    c.d = 0;
    
    if (r <= 0) return c;
    
    int n = (1 << r) - 1;
    int k = n - r;
    
    c.H = (bit_t**)malloc(r * sizeof(bit_t*));
    if (!c.H) return c;
    
    for (int i = 0; i < r; i++) 
    {
        c.H[i] = (bit_t*)malloc(n * sizeof(bit_t));
        if (!c.H[i]) 
        {
            for (int j = 0; j < i; j++) free(c.H[j]);
            free(c.H);
            c.H = NULL;
            return c;
        }
        
        for (int j = 0; j < n; j++) c.H[i][j] = __0;
    }
    
    for (int i = 0; i < r; i++)
        for (int j = 0; j < n; j++) c.H[i][j] = __0;
    
    for (int j = 0; j < n; j++) 
    {
        int posicion = j + 1;
        for (int i = 0; i < r; i++)
            c.H[i][j] = (posicion & (1 << i)) ? __1 : __0;
    }
    
    c.n = n;
    c.m = k;
    
    c.G = (bit_t**)malloc(k * sizeof(bit_t*));
    if (!c.G) 
    {
        for (int i = 0; i < r; i++) free(c.H[i]);
        free(c.H);
        c.H = NULL;
        return c;
    }
    
    for (int i = 0; i < k; i++) 
    {
        c.G[i] = (bit_t*)malloc(n * sizeof(bit_t));
        if (!c.G[i]) 
        {
            for (int j = 0; j < i; j++) free(c.G[j]);
            free(c.G);
            c.G = NULL;
            for (int j = 0; j < r; j++) free(c.H[j]);
            free(c.H);
            c.H = NULL;
            return c;
        }
        
        for (int j = 0; j < n; j++) c.G[i][j] = __0;
    }
    
    int* posicionesParidad = (int*)malloc(r * sizeof(int));
    int* posicionesInfo = (int*)malloc(k * sizeof(int));
    
    int idxParidad = 0;
    int idxInfo = 0;
    
    for (int i = 1; i <= n; i++)
        if ((i & (i - 1)) == 0)
            posicionesParidad[idxParidad++] = i - 1;
        else
            posicionesInfo[idxInfo++] = i - 1;
    
    for (int i = 0; i < k; i++) 
    {
        c.G[i][posicionesInfo[i]] = __1;
        for (int j = 0; j < r; j++) 
        {
            int suma = 0;
            for (int l = 0; l < k; l++) 
                if (c.G[i][posicionesInfo[l]] == __1 && c.H[j][posicionesInfo[l]] == __1) suma ^= 1;
            c.G[i][posicionesParidad[j]] = suma ? __1 : __0;
        }
    }
    
    free(posicionesParidad);
    free(posicionesInfo);
    
    c.d = 3;
    c.t = 1;
    c.s = k;
    
    return c;
}

/**
 * @brief Extrae un bit de un entero corto.
 * 
 * @param s Entero corto
 * @return Bit extraído (__0 o __1)
 */
bit_t sacarBit(short int s) 
{
    return (s & 1) ? __1 : __0;
}

/**
 * @brief Determina si un bit en una posición dada es un bit de información.
 * 
 * En un código sistemático [I|A], los primeros k bits son de información.
 * 
 * @param b Matriz generadora
 * @param i Índice del bit de información (0 a m-1)
 * @param j Posición en la palabra codificada (0 a n-1)
 * @return TRUE si es bit de información, FALSE en caso contrario
 */
boolean bitEsDeInfo(bit_t** b, int i, int j) 
{
    if (!b || i < 0 || j < 0) return FALSE;
    return (j == i) ? TRUE : FALSE;
}

/**
 * @brief Cambia el valor de un bit en una palabra.
 * 
 * @param p Palabra
 * @param posicion Posición del bit a cambiar
 */
void cambiarBit(palabra p, int posicion) 
{
    p[posicion] = p[posicion] == __1 ? __0 : __1;
}

/**
 * @brief Lee un hiperplano desde teclado.
 * 
 * Solicita al usuario el nombre de las variables (un carácter cada una), el número de ecuaciones (entre 1 y 4),
 * y los coeficientes de cada variable y el término independiente para cada ecuación.
 * Comprueba que en cada ecuación haya al menos un coeficiente distinto de cero.
 * 
 * @param dimension Número de variables del hiperplano.
 * @return Estructura hiperplano leída.
 */
hiperplano leerHiperplano(int dimension)
{
    hiperplano h;
    h.dimension = dimension;
    h.nombresVariables = (char*)malloc((dimension + 1) * sizeof(char));
    
    printf("Introduce el nombre de las %d variables (un solo carácter cada una, sin espacios):\n", dimension);
    for (int i = 0; i < dimension; i++) 
    {
        printf("Variable %d: ", i + 1);
        char nombre;
        do
            nombre = getchar();
        while (nombre == '\n' || nombre == ' ');
        h.nombresVariables[i] = nombre;
    }
    h.nombresVariables[dimension] = '\0';

    do 
    {
        printf("Introduce el número de ecuaciones (entre 1 y %d): ", dimension - 1);
        scanf("%d", &h.ecuaciones);
    } while (h.ecuaciones < 1 || h.ecuaciones > dimension - 1);

    int total = dimension * h.ecuaciones;
    h.info = (tipoInfoHiperplano*)malloc(total * sizeof(tipoInfoHiperplano));

    for (int eq = 0; eq < h.ecuaciones; eq++) 
    {
        printf("Ecuación %d:\n", eq + 1);
        int algunoNoCero = 0;
        for (int var = 0; var < dimension; var++) 
        {
            printf("  Coeficiente de %c: ", h.nombresVariables[var]);
            scanf("%f", &h.info[eq * dimension + var]);
            if (h.info[eq * dimension + var] != 0.0f) algunoNoCero = 1;
        }
        if (!algunoNoCero) 
        {
            printf("  Error: la ecuación debe tener al menos un coeficiente distinto de cero.\n");
            eq--;
        }
    }
    while (getchar() != '\n'); // Limpiar buffer
    return h;
}

/**
 * @brief Imprime un hiperplano por pantalla en forma de ecuaciones.
 * 
 * Omite los monomios cuyo coeficiente es 0. Muestra cada ecuación en la forma ax+by+cz+...=0.
 * 
 * @param h Hiperplano a imprimir.
 */
void imprimirHiperplano(hiperplano h) 
{
    for (int eq = 0; eq < h.ecuaciones; eq++) 
    {
        int primero = 1;
        for (int var = 0; var < h.dimension; var++) 
        {
            float coef = h.info[eq * h.dimension + var];
            if (coef != 0.0f) 
            {
                if (!primero && coef > 0) printf("+");
                if (coef == 1.0f) printf("%c", h.nombresVariables[var]);
                else if (coef == -1.0f) printf("-%c", h.nombresVariables[var]);
                else 
                {
                    if (coef == (int)coef)
                        printf("%d%c", (int)coef, h.nombresVariables[var]);
                    else
                        printf("%.2f%c", coef, h.nombresVariables[var]);
                }
                primero = 0;
            }
        }
        printf("=0\n");
    }
}

/**
 * @brief Calcula el subespacio ortogonal al definido por el hiperplano.
 * 
 * Para un hiperplano definido por ecuaciones Ax=b, el subespacio ortogonal
 * contiene los vectores ortogonales a las filas de A.
 * 
 * @param h Hiperplano original.
 * @return Hiperplano ortogonal (subespacio ortogonal).
 */
hiperplano hiperplanoOrtogonal(hiperplano h) 
{
    hiperplano ort;
    ort.dimension = h.dimension;
    ort.ecuaciones = h.dimension - h.ecuaciones;
    if (ort.ecuaciones <= 0) 
    {
        ort.ecuaciones = 0;
        ort.nombresVariables = NULL;
        ort.info = NULL;
        return ort;
    }
    
    ort.nombresVariables = (char*)malloc((h.dimension + 1) * sizeof(char));
    strcpy(ort.nombresVariables, h.nombresVariables);
    
    int totalOrt = ort.ecuaciones * h.dimension;
    ort.info = (tipoInfoHiperplano*)calloc(totalOrt, sizeof(tipoInfoHiperplano));
    
    tipoInfoHiperplano** matriz = (tipoInfoHiperplano**)malloc(h.ecuaciones * sizeof(tipoInfoHiperplano*));
    for (int i = 0; i < h.ecuaciones; i++) 
    {
        matriz[i] = (tipoInfoHiperplano*)malloc(h.dimension * sizeof(tipoInfoHiperplano));
        for (int j = 0; j < h.dimension; j++)
            matriz[i][j] = h.info[i * h.dimension + j];
    }
    
    int* filaPivote = (int*)malloc(h.dimension * sizeof(int));
    int* colPivote = (int*)malloc(h.ecuaciones * sizeof(int));
    for (int i = 0; i < h.dimension; i++) filaPivote[i] = -1;
    for (int i = 0; i < h.ecuaciones; i++) colPivote[i] = -1;
    
    int fila = 0;
    for (int col = 0; col < h.dimension && fila < h.ecuaciones; col++) 
    {
        int pivotRow = -1;
        for (int i = fila; i < h.ecuaciones; i++) 
        {
            if (matriz[i][col] != 0.0f) 
            {
                pivotRow = i;
                break;
            }
        }
        
        if (pivotRow != -1) 
        {
            if (pivotRow != fila) 
            {
                for (int j = 0; j < h.dimension; j++) 
                {
                    tipoInfoHiperplano temp = matriz[fila][j];
                    matriz[fila][j] = matriz[pivotRow][j];
                    matriz[pivotRow][j] = temp;
                }
            }
            
            tipoInfoHiperplano pivote = matriz[fila][col];
            for (int j = 0; j < h.dimension; j++) matriz[fila][j] /= pivote;
            
            // Eliminar esta variable de las otras filas
            for (int i = 0; i < h.ecuaciones; i++) 
            {
                if (i != fila && matriz[i][col] != 0.0f) 
                {
                    tipoInfoHiperplano factor = matriz[i][col];
                    for (int j = 0; j < h.dimension; j++)
                        matriz[i][j] -= factor * matriz[fila][j];
                }
            }
            
            // Registrar pivote
            filaPivote[col] = fila;
            colPivote[fila] = col;
            fila++;
        }
    }
    
    int* esLibre = (int*)malloc(h.dimension * sizeof(int));
    for (int i = 0; i < h.dimension; i++)
        esLibre[i] = (filaPivote[i] == -1) ? 1 : 0;
    
    int ecuacionActual = 0;
    for (int i = 0; i < h.dimension; i++) 
    {
        if (esLibre[i]) 
        {
            for (int j = 0; j < h.dimension; j++) 
            {
                if (j == i)
                    ort.info[ecuacionActual * h.dimension + j] = 1.0f;
                else if (!esLibre[j]) 
                {
                    // Variable básica: usar coeficiente de la matriz escalonada
                    int filaPiv = filaPivote[j];
                    ort.info[ecuacionActual * h.dimension + j] = -matriz[filaPiv][i];
                } else
                    ort.info[ecuacionActual * h.dimension + j] = 0.0f;
            }
            ecuacionActual++;
        }
    }
    
    while (ecuacionActual < ort.ecuaciones)
    {
        for (int j = 0; j < h.dimension; j++)
            ort.info[ecuacionActual * h.dimension + j] = (j == ecuacionActual) ? 1.0f : 0.0f;
        ecuacionActual++;
    }
    
    for (int i = 0; i < h.ecuaciones; i++) free(matriz[i]);
    free(matriz);
    free(filaPivote);
    free(colPivote);
    free(esLibre);
    
    return ort;
}

/**
 * @brief Calcula el hiperplano producto de dos hiperplanos de la misma dimensión.
 * 
 * El hiperplano producto se obtiene sumando los coeficientes de las variables y los términos independientes
 * de la ecuación 0 de ambos hiperplanos. Ambos deben tener la misma dimensión.
 * 
 * @param h1 Primer hiperplano.
 * @param h2 Segundo hiperplano.
 * @return Hiperplano producto.
 */
hiperplano hiperplanoInterseccion(hiperplano h1, hiperplano h2) 
{
    if (h1.dimension != h2.dimension) 
    {
        printf("Error: los hiperplanos deben tener la misma dimensión.\n");
        hiperplano vacio = {0, 0, NULL, NULL};
        return vacio;
    }
    
    hiperplano resultado;
    resultado.dimension = h1.dimension;
    
    int maxEcuaciones = h1.ecuaciones + h2.ecuaciones;
    
    tipoInfoHiperplano** matrizTemp = (tipoInfoHiperplano**)malloc(maxEcuaciones * sizeof(tipoInfoHiperplano*));
    for (int i = 0; i < maxEcuaciones; i++)
        matrizTemp[i] = (tipoInfoHiperplano*)malloc(resultado.dimension * sizeof(tipoInfoHiperplano));
    
    for (int i = 0; i < h1.ecuaciones; i++)
        for (int j = 0; j < resultado.dimension; j++)
            matrizTemp[i][j] = h1.info[i * h1.dimension + j];
    
    for (int i = 0; i < h2.ecuaciones; i++)
        for (int j = 0; j < resultado.dimension; j++)
            matrizTemp[h1.ecuaciones + i][j] = h2.info[i * h2.dimension + j];
    
    int filaActual = 0;
    int* filasIndependientes = (int*)calloc(maxEcuaciones, sizeof(int));
    
    for (int col = 0; col < resultado.dimension && filaActual < maxEcuaciones; col++) 
    {
        int filaPivote = -1;
        for (int i = filaActual; i < maxEcuaciones; i++) 
        {
            if (matrizTemp[i][col] != 0.0f) 
            {
                filaPivote = i;
                break;
            }
        }
        
        if (filaPivote != -1) 
        {
            filasIndependientes[filaActual] = 1;
            
            if (filaPivote != filaActual) 
            {
                for (int j = 0; j < resultado.dimension; j++) 
                {
                    tipoInfoHiperplano temp = matrizTemp[filaActual][j];
                    matrizTemp[filaActual][j] = matrizTemp[filaPivote][j];
                    matrizTemp[filaPivote][j] = temp;
                }
            }
            
            tipoInfoHiperplano pivote = matrizTemp[filaActual][col];
            for (int j = 0; j < resultado.dimension; j++)
                matrizTemp[filaActual][j] /= pivote;
            
            for (int i = 0; i < maxEcuaciones; i++) 
            {
                if (i != filaActual && matrizTemp[i][col] != 0.0f) 
                {
                    tipoInfoHiperplano factor = matrizTemp[i][col];
                    for (int j = 0; j < resultado.dimension; j++)
                        matrizTemp[i][j] -= factor * matrizTemp[filaActual][j];
                }
            }
            
            filaActual++;
        }
    }
    
    resultado.ecuaciones = 0;
    for (int i = 0; i < maxEcuaciones; i++) if (filasIndependientes[i]) resultado.ecuaciones++;
    
    resultado.nombresVariables = (char*)malloc((resultado.dimension + 1) * sizeof(char));
    strcpy(resultado.nombresVariables, h1.nombresVariables);
    resultado.info = (tipoInfoHiperplano*)malloc(resultado.ecuaciones * resultado.dimension * sizeof(tipoInfoHiperplano));
    
    int ecuacionResultado = 0;
    for (int i = 0; i < maxEcuaciones; i++) 
    {
        if (filasIndependientes[i]) 
        {
            for (int j = 0; j < resultado.dimension; j++)
                resultado.info[ecuacionResultado * resultado.dimension + j] = matrizTemp[i][j];
            ecuacionResultado++;
        }
    }
    
    for (int i = 0; i < maxEcuaciones; i++) free(matrizTemp[i]);
    free(matrizTemp);
    free(filasIndependientes);
    
    return resultado;
}


/**
 * Crea un autómata finito determinista o no determinista.
 * @param simbolos Lista de símbolos del alfabeto.
 * @param numSimbolos Número de símbolos.
 * @param estados Lista de estados.
 * @param numEstados Número de estados.
 * @param transiciones Matriz de transiciones [numEstados][numSimbolos]. '\0' si no hay transición.
 * @param estadoInicial Estado inicial (debe estar en estados[]).
 * @param estadosFinales Lista de estados finales (todos deben estar en estados[]).
 * @param numEstadosFinales Cantidad de estados finales.
 * @return Puntero al automata creado o NULL si hubo error.
 */
tipoAutomata* crearAutomata(
    string simbolos, int numSimbolos,
    string* estados, int numEstados,
    string **transiciones,
    string estadoInicial,
    string *estadosFinales, int numEstadosFinales
) 
{
    if (!simbolos || !estados || !transiciones || !estadoInicial || !estadosFinales) return NULL;
    if (numSimbolos <= 0 || numEstados <= 0 || numEstadosFinales <= 0) return NULL;

    boolean encontrado = FALSE;
    for (int i = 0; i < numEstados; i++) 
    {
        if (strcmp(estados[i], estadoInicial) == 0) 
        {
            encontrado = TRUE;
            break;
        }
    }
    if (!encontrado) return NULL;
    for (int i = 0; i < numEstadosFinales; i++) 
    {
        encontrado = FALSE;
        for (int j = 0; j < numEstados; j++) 
        {
            if (strcmp(estadosFinales[i], estados[j]) == 0) 
            {
                encontrado = TRUE;
                break;
            }
        }
        if (!encontrado) return NULL;
    }

    tipoAutomata* aut = (tipoAutomata*)malloc(sizeof(tipoAutomata));
    if (!aut) return NULL;

    aut->simbolos = (char*)malloc(sizeof(char) * numSimbolos);
    if (!aut->simbolos) { free(aut); return NULL; }
    memcpy(aut->simbolos, simbolos, sizeof(char) * numSimbolos);
    aut->numSimbolos = numSimbolos;

    aut->estados = (string*)malloc(sizeof(string) * numEstados);
    if (!aut->estados) { free(aut->simbolos); free(aut); return NULL; }
    for (int i = 0; i < numEstados; i++)
        aut->estados[i] = strdup(estados[i]);
    aut->numEstados = numEstados;

    aut->estadoInicial = strdup(estadoInicial);

    aut->estadosFinales = (string*)malloc(sizeof(string) * numEstadosFinales);
    for (int i = 0; i < numEstadosFinales; i++) 
        aut->estadosFinales[i] = strdup(estadosFinales[i]);
    aut->numEstadosFinales = numEstadosFinales;

    aut->transiciones = (string**)malloc(sizeof(string*) * numEstados);
    if (!aut->transiciones) return NULL;
    for (int i = 0; i < numEstados; i++) 
    {
        aut->transiciones[i] = (string*)malloc(sizeof(string) * numSimbolos);
        for (int j = 0; j < numSimbolos; j++)
            aut->transiciones[i][j] = transiciones[i][j] ? strdup(transiciones[i][j]) : NULL;
    }

    return aut;
}

/**
 * Evalúa una cadena de símbolos sobre el autómata.
 * @param automata El autómata.
 * @param cadena Cadena de símbolos a evaluar.
 * @return TRUE si acepta, FALSE si hay error o no acepta.
 */
int evaluarCadena(tipoAutomata* aut, string cadena) 
{
    if (!aut || !cadena) return FALSE;
    string estadoActual = aut->estadoInicial;
    for (int i = 0; cadena[i] != '\0'; i++)
    {
        char simbolo = cadena[i];
        int simboloIndex = -1;
        for (int j = 0; j < aut->numSimbolos; j++) 
        {
            if (aut->simbolos[j] == simbolo) 
            {
                simboloIndex = j;
                break;
            }
        }
        if (simboloIndex == -1) return FALSE;
        int estadoIndex = -1;
        for (int j = 0; j < aut->numEstados; j++) 
        {
            if (strcmp(aut->estados[j], estadoActual) == 0) 
            {
                estadoIndex = j;
                break;
            }
        }
        if (estadoIndex == -1) return FALSE;
        string siguiente = aut->transiciones[estadoIndex][simboloIndex];
        if (!siguiente) return FALSE;
        estadoActual = siguiente;
    }
    for (int i = 0; i < aut->numEstadosFinales; i++)
        if (strcmp(estadoActual, aut->estadosFinales[i]) == 0) return TRUE;
    return FALSE;
}

/**
 * Libera toda la memoria usada por el autómata.
 * @param automata El autómata a destruir.
 */
void destruirAutomata(tipoAutomata* aut) 
{
    if (!aut) return;
    free(aut->simbolos);
    for (int i = 0; i < aut->numEstados; i++) free(aut->estados[i]);
    free(aut->estados);
    free(aut->estadoInicial);
    for (int i = 0; i < aut->numEstadosFinales; i++) free(aut->estadosFinales[i]);
    free(aut->estadosFinales);
    for (int i = 0; i < aut->numEstados; i++) 
    {
        for (int j = 0; j < aut->numSimbolos; j++)
            if (aut->transiciones[i][j]) free(aut->transiciones[i][j]);
        free(aut->transiciones[i]);
    }
    free(aut->transiciones);
    free(aut);
}


void contarCombinaciones(int* puntuaciones, int tam, int repeticiones, int sumaObjetivo, long long* favorables, long long* totales) 
{
    if (!puntuaciones || tam <= 0 || repeticiones <= 0 || !favorables || !totales) return;
    *favorables = 0;
    *totales = pow(tam, repeticiones);
    
    int* combinacion = (int*)malloc(repeticiones * sizeof(int));
    if (!combinacion) return;
    
    for (int i = 0; i < repeticiones; i++) combinacion[i] = 0;
    
    boolean continuar = TRUE;
    while (continuar) 
    {
        int suma = 0;
        for (int i = 0; i < repeticiones; i++)
            suma += puntuaciones[combinacion[i]];
        
        if (suma >= sumaObjetivo) (*favorables)++;
        
        int pos = repeticiones - 1;
        while (pos >= 0) 
        {
            combinacion[pos]++;
            if (combinacion[pos] >= tam) 
            {
                combinacion[pos] = 0;
                pos--;
            } else break;
        }
        
        if (pos < 0) continuar = FALSE;
    }
    
    free(combinacion);
}

/**
 * Calcula la probabilidad (en porcentaje) de obtener una puntuación igual o mayor
 * sumando varios valores de un conjunto dado de puntuaciones posibles.
 * 
 * @param puntuaciones Array de posibles puntuaciones a usar.
 * @param tam Tamaño del array de puntuaciones.
 * @param repeticiones Número de veces que se elige una puntuación.
 * @param sumaObjetivo Puntuación mínima a alcanzar.
 * @return Probabilidad (entre 0 y 100) de alcanzar al menos la sumaObjetivo.
 * @example double prob = calcularProbabilidad([1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 15, 18, 21, 25], 15, 8, 100); // Probabilidad de obtener al menos 100 puntos con 8 carreras en ese sistema de puntuación.
 */
double calcularProbabilidadPuntosParciales(int* puntuaciones, int tam, int repeticiones, int sumaObjetivo) 
{
    if (!puntuaciones || tam <= 0 || repeticiones <= 0 || sumaObjetivo < 0) return 0.0;
    
    long long favorables = 0;
    long long totales = 0;

    contarCombinaciones(puntuaciones, tam, repeticiones, sumaObjetivo, &favorables, &totales);

    if (totales == 0) return 0.0;
    return (double)favorables / totales * 100.0;
}


/*****************************************************************************************************************/
/********************************************** ESTADÍSTICA *****************************************************/
/*****************************************************************************************************************/

/**
 * Calcula las combinaciones de n sobre k en coma flotante, evitando desbordamientos.
 * @param n Número total de elementos.
 * @param k Número de elementos a elegir.
 * @return C(n,k) como double, o 0 si los parámetros no son válidos.
 */
double combinacionesD(int n, int k) {
    if (k < 0 || n < 0 || k > n) return 0.0;
    if (k > n - k) k = n - k;
    double res = 1.0;
    for (int i = 0; i < k; i++) res = res * (double)(n - i) / (double)(i + 1);
    return res;
}

/**
 * Probabilidad de la unión de dos sucesos: P(A∪B) = P(A) + P(B) - P(A∩B).
 * @param pa Probabilidad de A.
 * @param pb Probabilidad de B.
 * @param pInterseccion Probabilidad de A∩B.
 * @return Probabilidad de A∪B.
 */
double probabilidadUnion(double pa, double pb, double pInterseccion) {
    return pa + pb - pInterseccion;
}

/**
 * Probabilidad de la intersección de dos sucesos: P(A∩B) = P(A) + P(B) - P(A∪B).
 * @param pa Probabilidad de A.
 * @param pb Probabilidad de B.
 * @param pInterseccion Probabilidad de A∪B.
 * @return Probabilidad de A∩B.
 */
double probabilidadInterseccion(double pa, double pb, double pUnion) {
    return pa + pb - pUnion;
}

/**
 * Probabilidad de la unión de dos sucesos incompatibles (mutuamente excluyentes):
 * P(A∪B) = P(A) + P(B), ya que P(A∩B) = 0.
 * @param pa Probabilidad de A.
 * @param pb Probabilidad de B.
 * @return Probabilidad de A∪B.
 */
double probabilidadUnionIncompatibles(double pa, double pb) {
    return pa + pb;
}

/**
 * Probabilidad de la intersección de dos sucesos independientes: P(A∩B) = P(A)·P(B).
 * @param pa Probabilidad de A.
 * @param pb Probabilidad de B.
 * @return Probabilidad de A∩B.
 */
double probabilidadInterseccionIndependientes(double pa, double pb) {
    return pa * pb;
}

/**
 * Probabilidad de la intersección a partir de la condicional: P(A∩B) = P(A|B)·P(B).
 * @param pCondicionada Probabilidad condicional P(A|B).
 * @param pCondicionante Probabilidad del suceso condicionante P(B).
 * @return Probabilidad de A∩B.
 */
double probabilidadInterseccionCondicional(double pCondicionada, double pCondicionante) {
    return pCondicionada * pCondicionante;
}

/**
 * Probabilidad condicional: P(A|B) = P(A∩B) / P(B).
 * @param pInterseccion Probabilidad de A∩B.
 * @param pCondicionante Probabilidad del suceso condicionante P(B).
 * @return P(A|B), o -1 si P(B) = 0.
 */
double probabilidadCondicional(double pInterseccion, double pCondicionante) {
    if (pCondicionante == 0.0) return -1.0;
    return pInterseccion / pCondicionante;
}

/**
 * Comprueba si dos sucesos son independientes: P(A∩B) == P(A)·P(B).
 * @param pa Probabilidad de A.
 * @param pb Probabilidad de B.
 * @param pInterseccion Probabilidad de A∩B.
 * @return TRUE si son independientes (con tolerancia 1e-9), FALSE en caso contrario.
 */
boolean sonIndependientes(double pa, double pb, double pInterseccion) {
    return fabs(pInterseccion - pa * pb) < 1e-9 ? TRUE : FALSE;
}

/**
 * Comprueba si dos sucesos son incompatibles (mutuamente excluyentes): P(A∩B) == 0.
 * @param pa Probabilidad de A.
 * @param pb Probabilidad de B.
 * @param pUnion Probabilidad de A∪B.
 * @return TRUE si son incompatibles, FALSE en caso contrario.
 */
boolean sonIncompatibles(double pa, double pb, double pUnion) {
    return fabs(probabilidadInterseccion(pa, pb, pUnion)) < 1e-9 ? TRUE : FALSE;
}

/**
 * Función de densidad de la distribución normal N(mu, sigma^2).
 * @param x Punto donde evaluar la densidad.
 * @param mu Media.
 * @param sigma Desviación estándar (> 0).
 * @return Valor de la densidad en x.
 */
double densidadNormal(double x, double mu, double sigma) {
    if (sigma <= 0.0) return 0.0;
    double z = (x - mu) / sigma;
    return exp(-0.5 * z * z) / (sigma * sqrt(2.0 * M_PI));
}

/**
 * Función de distribución acumulada de la normal estándar N(0,1): P(Z <= z).
 * @param z Valor tipificado.
 * @return P(Z <= z).
 */
double distribucionNormalEstandar(double z) {
    return 0.5 * erfc(-z / sqrt(2.0));
}

/**
 * Función de distribución acumulada de la normal N(mu, sigma^2): P(X <= x).
 * @param x Punto donde evaluar.
 * @param mu Media.
 * @param sigma Desviación estándar (> 0).
 * @return P(X <= x).
 */
double distribucionNormal(double x, double mu, double sigma) {
    if (sigma <= 0.0) return 0.0;
    return distribucionNormalEstandar((x - mu) / sigma);
}

/**
 * Probabilidad de que una normal caiga entre a y b: P(a <= X <= b).
 * @param a Límite inferior.
 * @param b Límite superior.
 * @param mu Media.
 * @param sigma Desviación estándar (> 0).
 * @return P(a <= X <= b).
 */
double probabilidadNormalEntre(double a, double b, double mu, double sigma) {
    return distribucionNormal(b, mu, sigma) - distribucionNormal(a, mu, sigma);
}

/**
 * Probabilidad puntual de la distribución binomial B(n, p): P(X = k).
 * @param n Número de ensayos.
 * @param k Número de éxitos.
 * @param p Probabilidad de éxito (0 <= p <= 1).
 * @return P(X = k).
 */
double probabilidadBinomial(int n, int k, double p) {
    if (k < 0 || k > n || p < 0.0 || p > 1.0) return 0.0;
    return combinacionesD(n, k) * pow(p, k) * pow(1.0 - p, n - k);
}

/**
 * Probabilidad acumulada de la binomial B(n, p): P(X <= k).
 * @param n Número de ensayos.
 * @param k Número de éxitos máximo.
 * @param p Probabilidad de éxito.
 * @return P(X <= k).
 */
double probabilidadBinomialAcumulada(int n, int k, double p) {
    if (k < 0) return 0.0;
    if (k >= n) return 1.0;
    double suma = 0.0;
    for (int i = 0; i <= k; i++) suma += probabilidadBinomial(n, i, p);
    return suma;
}

/**
 * Probabilidad de que una binomial caiga entre k1 y k2: P(k1 <= X <= k2).
 * @param n Número de ensayos.
 * @param k1 Límite inferior.
 * @param k2 Límite superior.
 * @param p Probabilidad de éxito.
 * @return P(k1 <= X <= k2).
 */
double probabilidadBinomialEntre(int n, int k1, int k2, double p) {
    if (k1 > k2) return 0.0;
    if (k1 < 0) k1 = 0;
    if (k2 > n) k2 = n;
    double suma = 0.0;
    for (int i = k1; i <= k2; i++) suma += probabilidadBinomial(n, i, p);
    return suma;
}

/**
 * Aproxima P(X = k) de una binomial B(n,p) mediante la normal N(np, np(1-p)).
 * Si correccionYates es TRUE aplica la corrección de continuidad de Yates:
 * P(X = k) ≈ P(k-0.5 <= N <= k+0.5).
 * @param n Número de ensayos.
 * @param k Número de éxitos.
 * @param p Probabilidad de éxito.
 * @param correccionYates TRUE para aplicar corrección por continuidad.
 * @return Aproximación normal de P(X = k).
 */
double binomialAproximadaNormal(int n, int k, double p, boolean correccionYates) {
    double mu = n * p;
    double sigma = sqrt(n * p * (1.0 - p));
    if (sigma <= 0.0) return 0.0;
    if (correccionYates)
        return probabilidadNormalEntre(k - 0.5, k + 0.5, mu, sigma);
    return densidadNormal(k, mu, sigma);
}

/**
 * Aproxima P(k1 <= X <= k2) de una binomial B(n,p) mediante la normal.
 * Con corrección de Yates usa el rango [k1-0.5, k2+0.5].
 * @param n Número de ensayos.
 * @param k1 Límite inferior.
 * @param k2 Límite superior.
 * @param p Probabilidad de éxito.
 * @param correccionYates TRUE para aplicar corrección por continuidad.
 * @return Aproximación normal de P(k1 <= X <= k2).
 */
double binomialAproximadaNormalEntre(int n, int k1, int k2, double p, boolean correccionYates) {
    double mu = n * p;
    double sigma = sqrt(n * p * (1.0 - p));
    if (sigma <= 0.0) return 0.0;
    double a = k1, b = k2;
    if (correccionYates) { a = k1 - 0.5; b = k2 + 0.5; }
    return probabilidadNormalEntre(a, b, mu, sigma);
}


/*****************************************************************************************************************/
/*********************************************** INTERVALOS *****************************************************/
/*****************************************************************************************************************/

/**
 * Crea un intervalo genérico a partir de sus extremos y de si están incluidos.
 * Usa -INFINITY o +INFINITY para representar semirrectas.
 * @param inf Extremo inferior.
 * @param sup Extremo superior.
 * @param infIncluido TRUE si el extremo inferior pertenece al intervalo.
 * @param supIncluido TRUE si el extremo superior pertenece al intervalo.
 * @return Intervalo creado (vacío si inf > sup o si es un punto sin inclusión).
 */
intervalo crearIntervalo(double inf, double sup, boolean infIncluido, boolean supIncluido) {
    intervalo i;
    if (isinf(inf)) infIncluido = FALSE;
    if (isinf(sup)) supIncluido = FALSE;
    if (inf > sup || (inf == sup && !(infIncluido && supIncluido))) {
        i.inf = 0; i.sup = 0; i.infIncluido = FALSE; i.supIncluido = FALSE; i.vacio = TRUE;
        return i;
    }
    i.inf = inf; i.sup = sup; i.infIncluido = infIncluido; i.supIncluido = supIncluido; i.vacio = FALSE;
    return i;
}

intervalo intervaloCerrado(double a, double b)       { return crearIntervalo(a, b, TRUE, TRUE); }
intervalo intervaloAbierto(double a, double b)        { return crearIntervalo(a, b, FALSE, FALSE); }
intervalo intervaloSemiabiertoIzq(double a, double b) { return crearIntervalo(a, b, FALSE, TRUE); }   // (a, b]
intervalo intervaloSemiabiertoDer(double a, double b) { return crearIntervalo(a, b, TRUE, FALSE); }   // [a, b)
intervalo semirrectaInferior(double b, boolean incluido) { return crearIntervalo(-INFINITY, b, FALSE, incluido); } // (-inf, b]
intervalo semirrectaSuperior(double a, boolean incluido) { return crearIntervalo(a, INFINITY, incluido, FALSE); }  // [a, +inf)
intervalo rectaReal(void) { return crearIntervalo(-INFINITY, INFINITY, FALSE, FALSE); }

intervalo intervaloVacio(void) {
    intervalo i = {0, 0, FALSE, FALSE, TRUE};
    return i;
}

boolean intervaloEsVacio(intervalo i) { return i.vacio; }

/**
 * Indica si un valor pertenece a un intervalo.
 * @param i Intervalo.
 * @param x Valor a comprobar.
 * @return TRUE si x pertenece a i, FALSE en caso contrario.
 */
boolean perteneceIntervalo(intervalo i, double x) {
    if (i.vacio) return FALSE;
    if (x < i.inf || (x == i.inf && !i.infIncluido)) return FALSE;
    if (x > i.sup || (x == i.sup && !i.supIncluido)) return FALSE;
    return TRUE;
}

/**
 * Calcula la intersección de dos intervalos.
 * @param a Primer intervalo.
 * @param b Segundo intervalo.
 * @return Intervalo intersección (puede ser vacío).
 */
intervalo interseccionIntervalos(intervalo a, intervalo b) {
    if (a.vacio || b.vacio) return intervaloVacio();
    if(a.inf > b.sup || a.sup < b.inf) return intervaloVacio();

    if(a.inf == b.sup && a.infIncluido && b.supIncluido) return intervaloCerrado(a.inf, b.sup);
    if(a.sup == b.inf && a.supIncluido && b.infIncluido) return intervaloCerrado(a.sup, b.inf);
    if(a.inf == b.sup && !(a.infIncluido || b.supIncluido)) return intervaloVacio();
    if(a.sup == b.inf && !(a.supIncluido || b.infIncluido)) return intervaloVacio();

    double inf; boolean infInc;
    if (a.inf > b.inf)      { inf = a.inf; infInc = a.infIncluido; }
    else if (a.inf < b.inf) { inf = b.inf; infInc = b.infIncluido; }
    else                    { inf = a.inf; infInc = a.infIncluido && b.infIncluido; }

    double sup; boolean supInc;
    if (a.sup < b.sup)      { sup = a.sup; supInc = a.supIncluido; }
    else if (a.sup > b.sup) { sup = b.sup; supInc = b.supIncluido; }
    else                    { sup = a.sup; supInc = a.supIncluido && b.supIncluido; }

    return crearIntervalo(inf, sup, infInc, supInc);
}

// Indica si dos intervalos no vacíos se solapan o se tocan (su unión es un único intervalo).
static boolean intervalosSeUnen(intervalo a, intervalo b) {
    if (a.inf > b.inf) { intervalo t = a; a = b; b = t; } // a empieza antes o igual
    if (a.sup > b.inf) return TRUE;                       // solapan
    if (a.sup == b.inf && (a.supIncluido || b.infIncluido)) return TRUE; // se tocan
    return FALSE;
}

// Une dos intervalos que se sabe que se solapan o tocan.
static intervalo fundirIntervalos(intervalo a, intervalo b) {
    double inf; boolean infInc;
    if (a.inf < b.inf)      { inf = a.inf; infInc = a.infIncluido; }
    else if (a.inf > b.inf) { inf = b.inf; infInc = b.infIncluido; }
    else                    { inf = a.inf; infInc = a.infIncluido || b.infIncluido; }
    double sup; boolean supInc;
    if (a.sup > b.sup)      { sup = a.sup; supInc = a.supIncluido; }
    else if (a.sup < b.sup) { sup = b.sup; supInc = b.supIncluido; }
    else                    { sup = a.sup; supInc = a.supIncluido || b.supIncluido; }
    return crearIntervalo(inf, sup, infInc, supInc);
}

/**
 * Calcula la unión de dos intervalos.
 * @param a Primer intervalo.
 * @param b Segundo intervalo.
 * @return Conjunto de intervalos (uno solo si se solapan/tocan, dos si son disjuntos).
 */
conjuntoIntervalos unionIntervalos(intervalo a, intervalo b) {
    if (a.vacio) return conjuntoDesdeIntervalo(b);
    if (b.vacio) return conjuntoDesdeIntervalo(a);
    if (intervalosSeUnen(a, b)) {
        intervalo u = fundirIntervalos(a, b);
        return conjuntoDesdeIntervalo(u);
    }
    intervalo dos[2];
    if (a.inf <= b.inf) { dos[0] = a; dos[1] = b; } else { dos[0] = b; dos[1] = a; }
    return crearConjuntoIntervalos(dos, 2);
}

/**
 * Muestra un intervalo por consola en notación matemática, p. ej. [2, 5) o (-inf, 3].
 * @param i Intervalo a mostrar.
 */
void mostrarIntervalo(intervalo i) {
    if (i.vacio) { printf("(vacio)"); return; }
    printf("%c", i.infIncluido ? '[' : '(');
    if (isinf(i.inf)) printf("-inf"); else printf("%g", i.inf);
    printf(", ");
    if (isinf(i.sup)) printf("+inf"); else printf("%g", i.sup);
    printf("%c", i.supIncluido ? ']' : ')');
}

/**
 * Crea un conjunto de intervalos copiando un array de intervalos.
 * @param trozos Array de intervalos.
 * @param numTrozos Número de intervalos.
 * @return Conjunto de intervalos.
 */
conjuntoIntervalos crearConjuntoIntervalos(intervalo *trozos, int numTrozos) {
    conjuntoIntervalos c;
    if (!trozos || numTrozos <= 0) { c.trozos = NULL; c.numTrozos = 0; return c; }
    c.trozos = malloc(numTrozos * sizeof(intervalo));
    c.numTrozos = 0;
    for (int i = 0; i < numTrozos; i++)
        if (!trozos[i].vacio) c.trozos[c.numTrozos++] = trozos[i];
    return c;
}

conjuntoIntervalos conjuntoVacio(void) {
    conjuntoIntervalos c = {NULL, 0};
    return c;
}

conjuntoIntervalos conjuntoDesdeIntervalo(intervalo i) {
    if (i.vacio) return conjuntoVacio();
    return crearConjuntoIntervalos(&i, 1);
}

// Ordena los intervalos de un conjunto por extremo inferior (inserción).
static void ordenarConjunto(conjuntoIntervalos *c) {
    for (int i = 1; i < c->numTrozos; i++) {
        intervalo key = c->trozos[i];
        int j = i - 1;
        while (j >= 0 && c->trozos[j].inf > key.inf) { c->trozos[j+1] = c->trozos[j]; j--; }
        c->trozos[j+1] = key;
    }
}

/**
 * Normaliza un conjunto de intervalos: ordena y funde los que se solapan o tocan.
 * @param c Conjunto de intervalos de entrada (no se modifica).
 * @return Conjunto normalizado con intervalos disjuntos.
 */
conjuntoIntervalos normalizarConjunto(conjuntoIntervalos c) {
    conjuntoIntervalos r = conjuntoVacio();
    if (c.numTrozos == 0) return r;
    conjuntoIntervalos tmp = crearConjuntoIntervalos(c.trozos, c.numTrozos);
    if (tmp.numTrozos == 0) { free(tmp.trozos); return r; }
    ordenarConjunto(&tmp);
    r.trozos = malloc(tmp.numTrozos * sizeof(intervalo));
    r.trozos[0] = tmp.trozos[0];
    r.numTrozos = 1;
    for (int i = 1; i < tmp.numTrozos; i++) {
        intervalo *ultimo = &r.trozos[r.numTrozos - 1];
        if (intervalosSeUnen(*ultimo, tmp.trozos[i]))
            *ultimo = fundirIntervalos(*ultimo, tmp.trozos[i]);
        else
            r.trozos[r.numTrozos++] = tmp.trozos[i];
    }
    free(tmp.trozos);
    return r;
}

/**
 * Calcula la unión de dos conjuntos de intervalos (resultado normalizado).
 * @param a Primer conjunto.
 * @param b Segundo conjunto.
 * @return Conjunto unión.
 */
conjuntoIntervalos unionConjuntos(conjuntoIntervalos a, conjuntoIntervalos b) {
    int total = a.numTrozos + b.numTrozos;
    if (total == 0) return conjuntoVacio();
    intervalo *todos = malloc(total * sizeof(intervalo));
    int n = 0;
    for (int i = 0; i < a.numTrozos; i++) todos[n++] = a.trozos[i];
    for (int i = 0; i < b.numTrozos; i++) todos[n++] = b.trozos[i];
    conjuntoIntervalos juntos = {todos, n};
    conjuntoIntervalos res = normalizarConjunto(juntos);
    free(todos);
    return res;
}

/**
 * Calcula la intersección de dos conjuntos de intervalos (resultado normalizado).
 * @param a Primer conjunto.
 * @param b Segundo conjunto.
 * @return Conjunto intersección.
 */
conjuntoIntervalos interseccionConjuntos(conjuntoIntervalos a, conjuntoIntervalos b) {
    intervalo *res = malloc((a.numTrozos * b.numTrozos + 1) * sizeof(intervalo));
    int n = 0;
    for (int i = 0; i < a.numTrozos; i++)
        for (int j = 0; j < b.numTrozos; j++) {
            intervalo inter = interseccionIntervalos(a.trozos[i], b.trozos[j]);
            if (!inter.vacio) res[n++] = inter;
        }
    conjuntoIntervalos crudo = {res, n};
    conjuntoIntervalos norm = normalizarConjunto(crudo);
    free(res);
    return norm;
}

/**
 * Muestra un conjunto de intervalos por consola, separando los trozos con " U ".
 * @param c Conjunto a mostrar.
 */
void mostrarConjuntoIntervalos(conjuntoIntervalos c) {
    if (c.numTrozos == 0) { printf("(vacio)"); return; }
    for (int i = 0; i < c.numTrozos; i++) {
        if (i > 0) printf(" U ");
        mostrarIntervalo(c.trozos[i]);
    }
}

/**
 * Libera la memoria de un conjunto de intervalos.
 * @param c Puntero al conjunto a liberar.
 */
void liberarConjuntoIntervalos(conjuntoIntervalos *c) {
    if (!c) return;
    free(c->trozos);
    c->trozos = NULL;
    c->numTrozos = 0;
}


/*****************************************************************************************************************/
/*********************************************** POLINOMIOS *****************************************************/
/*****************************************************************************************************************/

/**
 * Crea un polinomio de grado dado con todos los coeficientes a cero
 * @param grado Grado del polinomio.
 * @return Polinomio creado (liberar con liberarPolinomio).
 */
polinomio crearPolinomio(int grado) {
    polinomio p;
    if (grado < 0) grado = 0;
    p.grado = grado;
    p.coef = calloc(grado + 1, sizeof(double));
    return p;
}

/**
 * Crea un polinomio copiando un array de coeficientes (coef[0] es el término independiente).
 * @param coef Array de coeficientes (grado+1 elementos).
 * @param grado Grado del polinomio.
 * @return Polinomio creado.
 */
polinomio crearPolinomioDesde(const double *coef, int grado) {
    polinomio p = crearPolinomio(grado);
    for (int i = 0; i <= grado; i++) p.coef[i] = coef[i];
    return p;
}

void liberarPolinomio(polinomio *p) {
    if (!p) return;
    free(p->coef);
    p->coef = NULL;
    p->grado = 0;
}

polinomio copiarPolinomio(polinomio p) {
    return crearPolinomioDesde(p.coef, p.grado);
}

/**
 * Devuelve el grado real del polinomio ignorando coeficientes de mayor grado nulos.
 * @param p Polinomio.
 * @return Grado real (0 si el polinomio es nulo).
 */
int gradoRealPolinomio(polinomio p) {
    int g = p.grado;
    while (g > 0 && fabs(p.coef[g]) < 1e-12) g--;
    return g;
}

/**
 * Evalúa el polinomio en un punto usando el método de Horner.
 * @param p Polinomio.
 * @param x Punto donde evaluar.
 * @return Valor de p(x).
 */
double evaluarPolinomio(polinomio p, double x) {
    double res = 0.0;
    for (int i = p.grado; i >= 0; i--) res = res * x + p.coef[i];
    return res;
}

/**
 * Muestra el polinomio por consola en orden de mayor a menor grado.
 * @param p Polinomio a mostrar.
 */
void mostrarPolinomio(polinomio p) {
    int g = gradoRealPolinomio(p);
    boolean primero = TRUE;
    for (int i = g; i >= 0; i--) {
        double c = p.coef[i];
        if (fabs(c) < 1e-12) continue;
        if (primero) {
            if (c < 0) printf("-");
            primero = FALSE;
        } else {
            printf(c < 0 ? " - " : " + ");
        }
        double a = fabs(c);
        if (i == 0) printf("%g", a);
        else {
            if (fabs(a - 1.0) > 1e-12) printf("%g", a);
            if (i == 1) printf("x");
            else printf("x^%d", i);
        }
    }
    if (primero) printf("0");
}

/**
 * Suma dos polinomios.
 * @param a Primer polinomio.
 * @param b Segundo polinomio.
 * @return Polinomio a + b.
 */
polinomio sumarPolinomios(polinomio a, polinomio b) {
    int g = a.grado > b.grado ? a.grado : b.grado;
    polinomio r = crearPolinomio(g);
    for (int i = 0; i <= a.grado; i++) r.coef[i] += a.coef[i];
    for (int i = 0; i <= b.grado; i++) r.coef[i] += b.coef[i];
    return r;
}

/**
 * Resta dos polinomios.
 * @param a Primer polinomio (minuendo).
 * @param b Segundo polinomio (sustraendo).
 * @return Polinomio a - b.
 */
polinomio restarPolinomios(polinomio a, polinomio b) {
    int g = a.grado > b.grado ? a.grado : b.grado;
    polinomio r = crearPolinomio(g);
    for (int i = 0; i <= a.grado; i++) r.coef[i] += a.coef[i];
    for (int i = 0; i <= b.grado; i++) r.coef[i] -= b.coef[i];
    return r;
}

/**
 * Multiplica dos polinomios.
 * @param a Primer polinomio.
 * @param b Segundo polinomio.
 * @return Polinomio a · b.
 */
polinomio multiplicarPolinomios(polinomio a, polinomio b) {
    polinomio r = crearPolinomio(a.grado + b.grado);
    for (int i = 0; i <= a.grado; i++)
        for (int j = 0; j <= b.grado; j++)
            r.coef[i + j] += a.coef[i] * b.coef[j];
    return r;
}

/**
 * Divide dos polinomios obteniendo cociente y resto (división larga).
 * @param dividendo Polinomio dividendo.
 * @param divisor Polinomio divisor (no nulo).
 * @param cociente Salida: polinomio cociente (debe liberarse).
 * @param resto Salida: polinomio resto (debe liberarse).
 * @return EXITO, o FALLO si el divisor es nulo.
 */
int dividirPolinomios(polinomio dividendo, polinomio divisor, polinomio *cociente, polinomio *resto) {
    int gd = gradoRealPolinomio(divisor);
    if (gd == 0 && fabs(divisor.coef[0]) < 1e-12) return FALLO;
    int gn = gradoRealPolinomio(dividendo);
    polinomio r = crearPolinomio(gn);
    for (int i = 0; i <= gn; i++) r.coef[i] = dividendo.coef[i];
    int gradoCoc = gn - gd;
    if (gradoCoc < 0) gradoCoc = 0;
    polinomio q = crearPolinomio(gradoCoc);
    for (int i = gn; i >= gd; i--) 
    {
        double factor = r.coef[i] / divisor.coef[gd];
        q.coef[i - gd] = factor;
        for (int j = 0; j <= gd; j++)
            r.coef[i - gd + j] -= factor * divisor.coef[j];
    }
    polinomio rest = crearPolinomio(gd > 0 ? gd - 1 : 0);
    for (int i = 0; i < gd && i <= gn; i++) rest.coef[i] = r.coef[i];
    liberarPolinomio(&r);
    *cociente = q;
    *resto = rest;
    return EXITO;
}

/**
 * Aplica la regla de Ruffini dividiendo el polinomio entre (x - raiz) y muestra
 * la tabla clásica de Ruffini por consola.
 * @param p Polinomio dividendo.
 * @param raiz Valor por el que se divide (la raíz candidata).
 * @param cociente Salida: polinomio cociente (debe liberarse). Puede ser NULL.
 * @param resto Salida: resto de la división. Puede ser NULL.
 * @return EXITO.
 */
int ruffiniPolinomio(polinomio p, double raiz, polinomio *cociente, double *resto) {
    int g = gradoRealPolinomio(p);
    double *b = malloc((g + 1) * sizeof(double));
    b[0] = p.coef[g];
    for (int i = 1; i <= g; i++) b[i] = p.coef[g - i] + raiz * b[i - 1];
    double rest = b[g];

    // Tabla de Ruffini
    printf("       |");
    for (int i = g; i >= 0; i--) printf(" %8g", p.coef[i]);
    printf("\n");
    printf("%6g |", raiz);
    printf(" %8s", "");
    for (int i = 0; i < g; i++) printf(" %8g", raiz * b[i]);
    printf("\n");
    printf("       +");
    for (int i = 0; i <= g; i++) printf("---------");
    printf("\n");
    printf("       |");
    for (int i = 0; i <= g; i++) printf(" %8g", b[i]);
    printf("   (resto = %g)\n", rest);

    if (cociente) {
        polinomio q = crearPolinomio(g > 0 ? g - 1 : 0);
        for (int i = 0; i < g; i++) q.coef[g - 1 - i] = b[i];
        *cociente = q;
    }
    if (resto) *resto = rest;
    free(b);
    return fabs(rest) < 1e-9 ? EXITO : FALLO;
}

// Calcula el resto de dividir p entre (x - raiz) sin imprimir la tabla.
static double restoRuffiniPoli(polinomio p, double raiz) {
    int g = gradoRealPolinomio(p);
    if (g < 0) return 0.0;
    double b = p.coef[g];
    for (int i = 1; i <= g; i++) b = p.coef[g - i] + raiz * b;
    return b;
}

// Acumula divisores enteros positivos de |valor| en el array dado, devolviendo cuántos hay.
static int divisoresDe(long valor, long *salida) {
    valor = labs(valor);
    int n = 0;
    if (valor == 0) { salida[n++] = 1; return n; }
    for (long d = 1; d <= valor; d++)
        if (valor % d == 0) salida[n++] = d;
    return n;
}

/**
 * Aplica Ruffini de forma repetida buscando raíces racionales y muestra todo el
 * proceso por consola, factorizando el polinomio tanto como sea posible.
 * @param p Polinomio a factorizar (no se modifica).
 */
void aplicarRuffini(polinomio p) {
    polinomio actual = copiarPolinomio(p);
    printf("Polinomio: ");
    mostrarPolinomio(actual);
    printf("\n\n");

    long divP[256], divQ[256];
    boolean algunaRaiz = FALSE;
    int g = gradoRealPolinomio(actual);
    while (g > 0) {
        int nP = divisoresDe((long)llround(actual.coef[0]), divP);
        int nQ = divisoresDe((long)llround(actual.coef[g]), divQ);
        double raizEncontrada = 0.0;
        boolean encontrada = FALSE;
        for (int i = 0; i < nP && !encontrada; i++) {
            for (int j = 0; j < nQ && !encontrada; j++) {
                for (int s = -1; s <= 1 && !encontrada; s += 2) {
                    double r = s * (double)divP[i] / (double)divQ[j];
                    if (fabs(restoRuffiniPoli(actual, r)) < 1e-9) {
                        raizEncontrada = r;
                        encontrada = TRUE;
                    }
                }
            }
        }
        if (!encontrada) break;
        printf("Raiz encontrada: x = %g\n", raizEncontrada);
        polinomio coc; double resto;
        if (ruffiniPolinomio(actual, raizEncontrada, &coc, &resto) != EXITO) break;
        printf("Cociente: ");
        mostrarPolinomio(coc);
        printf("\n\n");
        liberarPolinomio(&actual);
        actual = coc;
        g = gradoRealPolinomio(actual);
        algunaRaiz = TRUE;
    }
    if (!algunaRaiz) printf("No se han encontrado raices racionales.\n");
    else 
    {
        printf("Factor restante (sin mas raices racionales): ");
        mostrarPolinomio(actual);
        printf("\n");
    }
    liberarPolinomio(&actual);
}


/*****************************************************************************************************************/
/************************************** FUNCIONES MATEMATICAS f(x) **********************************************/
/*****************************************************************************************************************/

/**
 * Crea un nodo constante.
 * @param v Valor de la constante.
 * @return Expresión constante.
 */
expresion exprConstante(double v) {
    nodoFuncion *n = malloc(sizeof(nodoFuncion));
    n->tipo = NODO_CONSTANTE; n->valor = v; n->izq = NULL; n->der = NULL;
    return n;
}

/**
 * Crea un nodo que representa la variable x.
 * @return Expresión variable.
 */
expresion exprVariable(void) {
    nodoFuncion *n = malloc(sizeof(nodoFuncion));
    n->tipo = NODO_VARIABLE; n->valor = 0; n->izq = NULL; n->der = NULL;
    return n;
}

/**
 * Crea un nodo de operación binaria.
 * @param tipo Tipo de operación (SUMA, RESTA, MULT, DIV, POTENCIA, RAIZ, LOG).
 * @param izq Subexpresión izquierda.
 * @param der Subexpresión derecha.
 * @return Expresión binaria.
 */
expresion exprBinaria(tipoNodoFuncion tipo, expresion izq, expresion der) {
    nodoFuncion *n = malloc(sizeof(nodoFuncion));
    n->tipo = tipo; n->valor = 0; n->izq = izq; n->der = der;
    return n;
}

/**
 * Crea un nodo de operación unaria.
 * @param tipo Tipo de operación (LN, EXP, SIN, COS, TAN, NEG).
 * @param arg Subexpresión argumento.
 * @return Expresión unaria.
 */
expresion exprUnaria(tipoNodoFuncion tipo, expresion arg) {
    nodoFuncion *n = malloc(sizeof(nodoFuncion));
    n->tipo = tipo; n->valor = 0; n->izq = arg; n->der = NULL;
    return n;
}

expresion copiarExpresion(expresion e) {
    if (!e) return NULL;
    nodoFuncion *n = malloc(sizeof(nodoFuncion));
    n->tipo = e->tipo; n->valor = e->valor;
    n->izq = copiarExpresion(e->izq);
    n->der = copiarExpresion(e->der);
    return n;
}

void liberarExpresion(expresion e) {
    if (!e) return;
    liberarExpresion(e->izq);
    liberarExpresion(e->der);
    free(e);
}

/**
 * Evalúa una expresión en un punto. Devuelve NAN si la función no está definida ahí. Es decir, calcula e(x).
 * @param e Expresión.
 * @param x Valor de la variable.
 * @return Valor de la función o NAN si no está definida.
 */
double evaluarExpresion(expresion e, double x) {
    if (!e) return NAN;
    double a, b;
    switch (e->tipo) {
        case NODO_CONSTANTE: return e->valor;
        case NODO_VARIABLE:  return x;
        case NODO_SUMA:      return evaluarExpresion(e->izq, x) + evaluarExpresion(e->der, x);
        case NODO_RESTA:     return evaluarExpresion(e->izq, x) - evaluarExpresion(e->der, x);
        case NODO_MULT:      return evaluarExpresion(e->izq, x) * evaluarExpresion(e->der, x);
        case NODO_DIV:
            a = evaluarExpresion(e->izq, x); b = evaluarExpresion(e->der, x);
            if (fabs(b) < 1e-300) return NAN;
            return a / b;
        case NODO_POTENCIA:
            a = evaluarExpresion(e->izq, x); b = evaluarExpresion(e->der, x);
            if (a < 0 && fabs(b - round(b)) > 1e-9) return NAN;
            if (a == 0 && b < 0) return NAN;
            return pow(a, b);
        case NODO_RAIZ: {
            a = evaluarExpresion(e->izq, x); b = evaluarExpresion(e->der, x); // a: radicando, b: indice
            if (fabs(b) < 1e-12) return NAN;
            if (a < 0) {
                double rb = round(b);
                if (fabs(rb - b) < 1e-9 && (((long)rb) % 2 != 0)) return -pow(-a, 1.0 / b);
                return NAN;
            }
            return pow(a, 1.0 / b);
        }
        case NODO_LOG:
            a = evaluarExpresion(e->izq, x); b = evaluarExpresion(e->der, x); // a: argumento, b: base
            if (a <= 0 || b <= 0 || fabs(b - 1.0) < 1e-12) return NAN;
            return log(a) / log(b);
        case NODO_LN:
            a = evaluarExpresion(e->izq, x);
            if (a <= 0) return NAN;
            return log(a);
        case NODO_EXP:  return exp(evaluarExpresion(e->izq, x));
        case NODO_SIN:  return sin(evaluarExpresion(e->izq, x));
        case NODO_COS:  return cos(evaluarExpresion(e->izq, x));
        case NODO_TAN:
            a = evaluarExpresion(e->izq, x);
            if (fabs(cos(a)) < 1e-12) return NAN;
            return tan(a);
        case NODO_NEG:  return -evaluarExpresion(e->izq, x);
    }
    return NAN;
}

/**
 * Muestra una expresión por consola en notación infija.
 * @param e Expresión a mostrar.
 */
void mostrarExpresion(expresion e) {
    if (!e) return;
    switch (e->tipo) {
        case NODO_CONSTANTE: printf("%g", e->valor); break;
        case NODO_VARIABLE:  printf("x"); break;
        case NODO_SUMA: printf("("); mostrarExpresion(e->izq); printf(" + "); mostrarExpresion(e->der); printf(")"); break;
        case NODO_RESTA: printf("("); mostrarExpresion(e->izq); printf(" - "); mostrarExpresion(e->der); printf(")"); break;
        case NODO_MULT: printf("("); mostrarExpresion(e->izq); printf(" * "); mostrarExpresion(e->der); printf(")"); break;
        case NODO_DIV: printf("("); mostrarExpresion(e->izq); printf(" / "); mostrarExpresion(e->der); printf(")"); break;
        case NODO_POTENCIA: printf("("); mostrarExpresion(e->izq); printf(")^("); mostrarExpresion(e->der); printf(")"); break;
        case NODO_RAIZ: printf("raiz_"); mostrarExpresion(e->der); printf("("); mostrarExpresion(e->izq); printf(")"); break;
        case NODO_LOG: printf("log_"); mostrarExpresion(e->der); printf("("); mostrarExpresion(e->izq); printf(")"); break;
        case NODO_LN: printf("ln("); mostrarExpresion(e->izq); printf(")"); break;
        case NODO_EXP: printf("e^("); mostrarExpresion(e->izq); printf(")"); break;
        case NODO_SIN: printf("sen("); mostrarExpresion(e->izq); printf(")"); break;
        case NODO_COS: printf("cos("); mostrarExpresion(e->izq); printf(")"); break;
        case NODO_TAN: printf("tan("); mostrarExpresion(e->izq); printf(")"); break;
        case NODO_NEG: printf("(-"); mostrarExpresion(e->izq); printf(")"); break;
    }
}

// atajos internos para construir derivadas
static expresion cte(double v) { return exprConstante(v); }
static expresion mul(expresion a, expresion b) { return exprBinaria(NODO_MULT, a, b); }
static expresion sum(expresion a, expresion b) { return exprBinaria(NODO_SUMA, a, b); }
static expresion res(expresion a, expresion b) { return exprBinaria(NODO_RESTA, a, b); }
static expresion divi(expresion a, expresion b) { return exprBinaria(NODO_DIV, a, b); }
static expresion pot(expresion a, expresion b) { return exprBinaria(NODO_POTENCIA, a, b); }

/**
 * Calcula la derivada simbólica de una expresión respecto de x.
 * @param e Expresión a derivar.
 * @return Nueva expresión que representa la derivada (debe liberarse).
 */
expresion derivarExpresion(expresion e) {
    if (!e) return cte(0);
    expresion u = e->izq, v = e->der;
    switch (e->tipo) {
        case NODO_CONSTANTE: return cte(0);
        case NODO_VARIABLE:  return cte(1);
        case NODO_SUMA:  return sum(derivarExpresion(u), derivarExpresion(v));
        case NODO_RESTA: return res(derivarExpresion(u), derivarExpresion(v));
        case NODO_MULT:  return sum(mul(derivarExpresion(u), copiarExpresion(v)),
                                    mul(copiarExpresion(u), derivarExpresion(v)));
        case NODO_DIV:   return divi(res(mul(derivarExpresion(u), copiarExpresion(v)),
                                         mul(copiarExpresion(u), derivarExpresion(v))),
                                     pot(copiarExpresion(v), cte(2)));
        case NODO_POTENCIA:
            // si el exponente es constante: c * u^(c-1) * u'
            if (v->tipo == NODO_CONSTANTE)
                return mul(mul(cte(v->valor), pot(copiarExpresion(u), cte(v->valor - 1))),
                           derivarExpresion(u));
            // caso general: u^v * (v'*ln(u) + v*u'/u)
            return mul(copiarExpresion(e),
                       sum(mul(derivarExpresion(v), exprUnaria(NODO_LN, copiarExpresion(u))),
                           divi(mul(copiarExpresion(v), derivarExpresion(u)), copiarExpresion(u))));
        case NODO_RAIZ:
            // u^(1/n): (1/n) * u^(1/n - 1) * u'   (n constante)
            if (v->tipo == NODO_CONSTANTE) {
                double n = v->valor;
                return mul(mul(cte(1.0 / n), pot(copiarExpresion(u), cte(1.0 / n - 1.0))),
                           derivarExpresion(u));
            }
            return cte(0);
        case NODO_LOG: // log_b(u) = ln(u)/ln(b): u' / (u * ln(b))   (b constante)
            return divi(derivarExpresion(u),
                        mul(copiarExpresion(u), exprUnaria(NODO_LN, copiarExpresion(v))));
        case NODO_LN:  return divi(derivarExpresion(u), copiarExpresion(u));
        case NODO_EXP: return mul(copiarExpresion(e), derivarExpresion(u));
        case NODO_SIN: return mul(exprUnaria(NODO_COS, copiarExpresion(u)), derivarExpresion(u));
        case NODO_COS: return mul(exprUnaria(NODO_NEG, exprUnaria(NODO_SIN, copiarExpresion(u))), derivarExpresion(u));
        case NODO_TAN: return divi(derivarExpresion(u), pot(exprUnaria(NODO_COS, copiarExpresion(u)), cte(2)));
        case NODO_NEG: return exprUnaria(NODO_NEG, derivarExpresion(u));
    }
    return cte(0);
}

/**
 * Calcula numéricamente el límite de una expresión cuando x tiende a x0.
 * @param e Expresión.
 * @param x0 Valor al que tiende x (puede ser INFINITY o -INFINITY).
 * @param direccion 0 = límite por ambos lados, -1 = por la izquierda, +1 = por la derecha.
 * @return Valor del límite, +-INFINITY si diverge, o NAN si no existe.
 */
double limiteExpresion(expresion e, double x0, int direccion) {
    if (isinf(x0)) {
        double sign = x0 > 0 ? 1.0 : -1.0;
        double v1 = evaluarExpresion(e, sign * 1e6);
        double v2 = evaluarExpresion(e, sign * 1e7);
        if (isnan(v2)) v2 = v1;
        if (isnan(v2)) return NAN;
        if (fabs(v2) > 1e10 && fabs(v2) >= fabs(v1)) return v2 > 0 ? INFINITY : -INFINITY;
        return v2;
    }
    if (direccion == 0) {
        double l = limiteExpresion(e, x0, -1);
        double r = limiteExpresion(e, x0, 1);
        if (isnan(l) || isnan(r)) return NAN;
        if (isinf(l) || isinf(r)) return (l == r) ? l : NAN;
        if (fabs(l - r) < 1e-4) return (l + r) / 2.0;
        return NAN;
    }
    double d = direccion > 0 ? 1.0 : -1.0;
    double v1 = evaluarExpresion(e, x0 + d * 1e-4);
    double v2 = evaluarExpresion(e, x0 + d * 1e-6);
    if (isnan(v2)) v2 = v1;
    if (isnan(v2)) return NAN;
    if (fabs(v2) > 1e10 && fabs(v2) >= fabs(v1)) return v2 > 0 ? INFINITY : -INFINITY;
    return v2;
}

// Indica si la expresión está definida (valor finito) en x.
static boolean definidaEn(expresion e, double x) {
    double v = evaluarExpresion(e, x);
    return (isfinite(v)) ? TRUE : FALSE;
}

// Afina por bisección el punto frontera entre xDef (definido) y xUndef (no definido).
static double afinarFrontera(expresion e, double xDef, double xUndef) {
    for (int i = 0; i < 60; i++) {
        double m = (xDef + xUndef) / 2.0;
        if (definidaEn(e, m)) xDef = m; else xUndef = m;
    }
    return (xDef + xUndef) / 2.0;
}

// Recolecta en 'lista' los denominadores (parte derecha de cada división) de la expresión.
static void recolectarDenominadores(expresion e, expresion *lista, int *n) {
    if (!e) return;
    if (e->tipo == NODO_DIV) lista[(*n)++] = e->der;
    recolectarDenominadores(e->izq, lista, n);
    recolectarDenominadores(e->der, lista, n);
}

// Afina por bisección una raíz de g entre a y b (donde cambia de signo).
static double bisectarRaiz(expresion g, double a, double b) {
    double fa = evaluarExpresion(g, a);
    for (int i = 0; i < 80; i++) {
        double m = (a + b) / 2.0;
        double fm = evaluarExpresion(g, m);
        if (!isfinite(fm)) return m;
        if (fa * fm <= 0) b = m; else { a = m; fa = fm; }
    }
    return (a + b) / 2.0;
}

// Redondea un valor frontera a un número "bonito" cercano (entero o medio) para
// mejorar tanto la presentación como la decisión de inclusión del extremo.
static double redondearFrontera(double v) {
    double r1 = round(v);
    if (fabs(v - r1) < 1e-4) return r1;
    double r2 = round(v * 2.0) / 2.0;
    if (fabs(v - r2) < 1e-4) return r2;
    return round(v * 1e6) / 1e6;
}

// Busca las raíces de g en [-R, R] por cambios de signo y devuelve cuántas encuentra.
static int raicesDe(expresion g, double R, double h, double *raices) {
    int n = 0;
    double prevX = -R;
    double prevF = evaluarExpresion(g, -R);
    for (double x = -R + h; x <= R + h / 2; x += h) {
        double f = evaluarExpresion(g, x);
        if (isfinite(f) && isfinite(prevF) && prevF * f <= 0 && !(prevF == 0 && f == 0)) {
            double r = bisectarRaiz(g, prevX, x);
            boolean repetida = FALSE;
            for (int i = 0; i < n; i++) if (fabs(raices[i] - r) < 1e-6) repetida = TRUE;
            if (!repetida) raices[n++] = r;
        }
        prevX = x; prevF = f;
    }
    return n;
}

/**
 * Calcula numéricamente el dominio de una expresión muestreando el eje real y
 * construyendo los intervalos donde la función está definida.
 * @param e Expresión.
 * @return Conjunto de intervalos que forman el dominio.
 */
conjuntoIntervalos dominioExpresion(expresion e) {
    const double R = 1000.0;
    const double paso = 0.005;
    int capacidad = 64;
    intervalo *trozos = malloc(capacidad * sizeof(intervalo));
    int n = 0;

    boolean enIntervalo = FALSE;
    double inicio = 0; boolean inicioInc = FALSE;
    double prevX = -R;
    boolean prevDef = definidaEn(e, -R);
    if (prevDef) { enIntervalo = TRUE; inicio = -INFINITY; inicioInc = FALSE; }

    for (double x = -R + paso; x <= R + paso/2; x += paso) {
        boolean def = definidaEn(e, x);
        if (def && !prevDef) {
            double frontera = redondearFrontera(afinarFrontera(e, x, prevX));
            inicio = frontera;
            inicioInc = definidaEn(e, frontera);
            enIntervalo = TRUE;
        } else if (!def && prevDef) {
            double frontera = redondearFrontera(afinarFrontera(e, prevX, x));
            boolean finInc = definidaEn(e, frontera);
            if (n >= capacidad) { capacidad *= 2; trozos = realloc(trozos, capacidad * sizeof(intervalo)); }
            trozos[n++] = crearIntervalo(inicio, frontera, inicioInc, finInc);
            enIntervalo = FALSE;
        }
        prevDef = def; prevX = x;
    }
    if (enIntervalo) {
        if (n >= capacidad) { capacidad *= 2; trozos = realloc(trozos, capacidad * sizeof(intervalo)); }
        trozos[n++] = crearIntervalo(inicio, INFINITY, inicioInc, FALSE);
    }
    conjuntoIntervalos crudo = {trozos, n};
    conjuntoIntervalos dom = normalizarConjunto(crudo);
    free(trozos);

    // Filtrado explícito de denominadores: se quitan del dominio los puntos donde
    // algún denominador se anula (polos que el muestreo por valores no detecta).
    int numDen = 0;
    // cota superior del número de divisiones = nodos del árbol; usamos un tope amplio
    expresion *dens = malloc(4096 * sizeof(expresion));
    recolectarDenominadores(e, dens, &numDen);
    double raices[4096];
    for (int d = 0; d < numDen; d++) {
        int nr = raicesDe(dens[d], R, paso, raices);
        for (int i = 0; i < nr; i++) {
            double r = redondearFrontera(raices[i]);
            intervalo dosLados[2];
            dosLados[0] = crearIntervalo(-INFINITY, r, FALSE, FALSE);
            dosLados[1] = crearIntervalo(r, INFINITY, FALSE, FALSE);
            conjuntoIntervalos sinPunto = crearConjuntoIntervalos(dosLados, 2);
            conjuntoIntervalos nuevo = interseccionConjuntos(dom, sinPunto);
            liberarConjuntoIntervalos(&sinPunto);
            liberarConjuntoIntervalos(&dom);
            dom = nuevo;
        }
    }
    free(dens);
    return dom;
}

/**
 * Calcula las asíntotas (verticales, horizontales y oblicuas) de una expresión.
 * @param e Expresión.
 * @return Estructura asintotas con la información encontrada (liberar con liberarAsintotas).
 */
asintotas calcularAsintotas(expresion e) {
    asintotas as;
    as.verticales = NULL; as.numVerticales = 0;
    as.tieneHorizontalPos = FALSE; as.horizontalPos = 0;
    as.tieneHorizontalNeg = FALSE; as.horizontalNeg = 0;
    as.tieneOblicuaPos = FALSE; as.oblicuaPosM = 0; as.oblicuaPosB = 0;
    as.tieneOblicuaNeg = FALSE; as.oblicuaNegM = 0; as.oblicuaNegB = 0;

    // Asíntotas verticales: fronteras finitas del dominio con límite infinito.
    conjuntoIntervalos dom = dominioExpresion(e);
    double *cand = malloc((2 * dom.numTrozos + 1) * sizeof(double));
    int nc = 0;
    for (int i = 0; i < dom.numTrozos; i++) {
        if (!isinf(dom.trozos[i].inf)) cand[nc++] = dom.trozos[i].inf;
        if (!isinf(dom.trozos[i].sup)) cand[nc++] = dom.trozos[i].sup;
    }
    as.verticales = malloc((nc + 1) * sizeof(double));
    for (int i = 0; i < nc; i++) {
        boolean repetida = FALSE;
        for (int j = 0; j < as.numVerticales; j++)
            if (fabs(as.verticales[j] - cand[i]) < 1e-6) repetida = TRUE;
        if (repetida) continue;
        double li = limiteExpresion(e, cand[i], -1);
        double ld = limiteExpresion(e, cand[i], 1);
        if (isinf(li) || isinf(ld)) as.verticales[as.numVerticales++] = cand[i];
    }
    free(cand);
    liberarConjuntoIntervalos(&dom);

    // Asíntotas horizontales.
    double lpos = limiteExpresion(e, INFINITY, 0);
    double lneg = limiteExpresion(e, -INFINITY, 0);
    if (isfinite(lpos)) { as.tieneHorizontalPos = TRUE; as.horizontalPos = lpos; }
    if (isfinite(lneg)) { as.tieneHorizontalNeg = TRUE; as.horizontalNeg = lneg; }

    // Asíntotas oblicuas (sólo si no hay horizontal en ese lado).
    if (!as.tieneHorizontalPos) {
        double X = 1e6;
        double m = evaluarExpresion(e, X) / X;
        double b = evaluarExpresion(e, X) - m * X;
        if (isfinite(m) && fabs(m) > 1e-9 && isfinite(b)) {
            as.tieneOblicuaPos = TRUE; as.oblicuaPosM = m; as.oblicuaPosB = b;
        }
    }
    if (!as.tieneHorizontalNeg) {
        double X = -1e6;
        double m = evaluarExpresion(e, X) / X;
        double b = evaluarExpresion(e, X) - m * X;
        if (isfinite(m) && fabs(m) > 1e-9 && isfinite(b)) {
            as.tieneOblicuaNeg = TRUE; as.oblicuaNegM = m; as.oblicuaNegB = b;
        }
    }
    return as;
}

/**
 * Muestra por consola las asíntotas calculadas.
 * @param a Estructura de asíntotas.
 */
void mostrarAsintotas(asintotas a) {
    if (a.numVerticales == 0) printf("Asintotas verticales: ninguna\n");
    else {
        printf("Asintotas verticales: ");
        for (int i = 0; i < a.numVerticales; i++) printf("x = %g%s", a.verticales[i], i < a.numVerticales - 1 ? ", " : "\n");
    }
    if (a.tieneHorizontalPos) printf("Asintota horizontal (x->+inf): y = %g\n", a.horizontalPos);
    else if (a.tieneOblicuaPos) printf("Asintota oblicua (x->+inf): y = %g x + %g\n", a.oblicuaPosM, a.oblicuaPosB);
    else printf("Asintota en x->+inf: ninguna\n");
    if (a.tieneHorizontalNeg) printf("Asintota horizontal (x->-inf): y = %g\n", a.horizontalNeg);
    else if (a.tieneOblicuaNeg) printf("Asintota oblicua (x->-inf): y = %g x + %g\n", a.oblicuaNegM, a.oblicuaNegB);
    else printf("Asintota en x->-inf: ninguna\n");
}

void liberarAsintotas(asintotas *a) {
    if (!a) return;
    free(a->verticales);
    a->verticales = NULL;
    a->numVerticales = 0;
}

/**
 * Crea una función definida a trozos copiando el array de trozos.
 * @param trozos Array de trozos (expresión + intervalo de validez).
 * @param numTrozos Número de trozos.
 * @return Función matemática.
 */
funcionMatematica crearFuncion(trozoFuncion *trozos, int numTrozos) {
    funcionMatematica f;
    f.numTrozos = numTrozos;
    f.trozos = malloc(numTrozos * sizeof(trozoFuncion));
    for (int i = 0; i < numTrozos; i++) {
        f.trozos[i].expr = copiarExpresion(trozos[i].expr);
        f.trozos[i].dominioTrozo = trozos[i].dominioTrozo;
    }
    return f;
}

/**
 * Evalúa una función definida a trozos en un punto.
 * @param f Función.
 * @param x Valor de la variable.
 * @return Valor de la función o NAN si x no cae en ningún trozo o no está definida.
 */
double evaluarFuncion(funcionMatematica f, double x) {
    for (int i = 0; i < f.numTrozos; i++)
        if (perteneceIntervalo(f.trozos[i].dominioTrozo, x))
            return evaluarExpresion(f.trozos[i].expr, x);
    return NAN;
}

/**
 * Calcula el dominio de una función a trozos: unión de (dominio de cada expresión
 * intersecado con el intervalo de validez del trozo).
 * @param f Función.
 * @return Conjunto de intervalos del dominio.
 */
conjuntoIntervalos dominioFuncion(funcionMatematica f) {
    conjuntoIntervalos total = conjuntoVacio();
    for (int i = 0; i < f.numTrozos; i++) {
        conjuntoIntervalos domExpr = dominioExpresion(f.trozos[i].expr);
        conjuntoIntervalos trozoConj = conjuntoDesdeIntervalo(f.trozos[i].dominioTrozo);
        conjuntoIntervalos valido = interseccionConjuntos(domExpr, trozoConj);
        conjuntoIntervalos nuevo = unionConjuntos(total, valido);
        liberarConjuntoIntervalos(&domExpr);
        liberarConjuntoIntervalos(&trozoConj);
        liberarConjuntoIntervalos(&valido);
        liberarConjuntoIntervalos(&total);
        total = nuevo;
    }
    return total;
}

/**
 * Muestra una función a trozos por consola.
 * @param f Función.
 */
void mostrarFuncion(funcionMatematica f) {
    for (int i = 0; i < f.numTrozos; i++) {
        printf("  f(x) = ");
        mostrarExpresion(f.trozos[i].expr);
        printf("   si x en ");
        mostrarIntervalo(f.trozos[i].dominioTrozo);
        printf("\n");
    }
}

void liberarFuncion(funcionMatematica *f) {
    if (!f) return;
    for (int i = 0; i < f->numTrozos; i++) liberarExpresion(f->trozos[i].expr);
    free(f->trozos);
    f->trozos = NULL;
    f->numTrozos = 0;
}


/*****************************************************************************************************************/
/**************************************** CALCULADORA DE MANOS DE CARTAS ****************************************/
/*****************************************************************************************************************/

/**
 * Genera una baraja configurable: numPalos x cartasPorPalo cartas normales, más
 * numJokers comodines (palo 'joker') y numWonders comodines superiores (palo 'wonder').
 * @param b Configuración de la baraja.
 * @param numCartasTotal Salida: número total de cartas generadas.
 * @return Array dinámico de cartas (liberar con free), o NULL si la configuración no es válida.
 */
carta* generarBarajaConfig(barajaConfig b, int *numCartasTotal) {
    if (b.numPalos < 0 || b.cartasPorPalo < 0 || b.numJokers < 0 || b.numWonders < 0) return NULL;
    int total = b.numPalos * b.cartasPorPalo + b.numJokers + b.numWonders;
    if (total <= 0) return NULL;
    carta *mazo = malloc(total * sizeof(carta));
    if (!mazo) return NULL;
    int idx = 0;
    for (int p = 0; p < b.numPalos; p++)
        for (int v = 1; v <= b.cartasPorPalo; v++) { mazo[idx].valor = v; mazo[idx].palo = (palo)p; idx++; }
    for (int i = 0; i < b.numJokers; i++)  { mazo[idx].valor = 0; mazo[idx].palo = joker;  idx++; }
    for (int i = 0; i < b.numWonders; i++) { mazo[idx].valor = 0; mazo[idx].palo = wonder; idx++; }
    if (numCartasTotal) *numCartasTotal = total;
    return mazo;
}

// Siembra el generador de aleatorios una sola vez.
static void sembrarUnaVez(void) {
    static int sembrado = 0;
    if (!sembrado) { srand((unsigned)time(NULL)); sembrado = 1; }
}

// Cuenta los wonders en una mano (regla del juego: nunca más de uno por mano).
static int contarWondersEnMano(carta *m, int n) {
    int c = 0;
    for (int i = 0; i < n; i++) if (m[i].palo == wonder) c++;
    return c;
}

// Devuelve TRUE si la mano respeta la regla de un máximo de un wonder.
static boolean manoValidaWonder(carta *m, int n) {
    return contarWondersEnMano(m, n) <= 1 ? TRUE : FALSE;
}

// Número de manos legales de tamaño k con la regla de max. 1 wonder en la baraja b.
static double manosLegalesTotales(barajaConfig b, int cartasMano) {
    int total = b.numPalos * b.cartasPorPalo + b.numJokers + b.numWonders;
    int sinWonder = total - b.numWonders;
    if (cartasMano <= 0 || cartasMano > total) return 0.0;
    double res = combinacionesD(sinWonder, cartasMano);
    if (b.numWonders >= 1 && cartasMano >= 1)
        res += b.numWonders * combinacionesD(sinWonder, cartasMano - 1);
    return res;
}

// Cuenta el máximo número de parejas en una mano (los jokers son comodines, los wonders nunca emparejan).
static int contarParejasMano(carta *m, int n, int maxValor) {
    int *cnt = calloc(maxValor + 1, sizeof(int));
    int jokers = 0;
    for (int i = 0; i < n; i++) {
        if (m[i].palo == wonder) continue;
        if (m[i].palo == joker) { jokers++; continue; }
        if (m[i].valor >= 1 && m[i].valor <= maxValor) cnt[m[i].valor]++;
    }
    int pares = 0, sueltas = 0;
    for (int v = 1; v <= maxValor; v++) { pares += cnt[v] / 2; sueltas += cnt[v] % 2; }
    int conSueltas = jokers < sueltas ? jokers : sueltas;
    pares += conSueltas; jokers -= conSueltas;
    pares += jokers / 2;
    free(cnt);
    return pares;
}

// Cuenta el máximo número de tríos en una mano (los jokers son comodines, los wonders nunca emparejan).
static int contarTriosMano(carta *m, int n, int maxValor) {
    int *cnt = calloc(maxValor + 1, sizeof(int));
    int jokers = 0;
    for (int i = 0; i < n; i++) {
        if (m[i].palo == wonder) continue;
        if (m[i].palo == joker) { jokers++; continue; }
        if (m[i].valor >= 1 && m[i].valor <= maxValor) cnt[m[i].valor]++;
    }
    int trios = 0, rem2 = 0, rem1 = 0;
    for (int v = 1; v <= maxValor; v++) {
        trios += cnt[v] / 3;
        int r = cnt[v] % 3;
        if (r == 2) rem2++; else if (r == 1) rem1++;
    }
    int uso = jokers < rem2 ? jokers : rem2;     // un joker convierte un grupo de 2 en trío
    trios += uso; jokers -= uso;
    uso = (jokers / 2) < rem1 ? (jokers / 2) : rem1; // dos jokers convierten un suelto en trío
    trios += uso; jokers -= uso * 2;
    trios += jokers / 3;                           // tres jokers forman un trío
    free(cnt);
    return trios;
}

// Cuenta el máximo número de cuartetos en una mano (jokers comodines, wonders no emparejan).
static int contarCuartetosMano(carta *m, int n, int maxValor) {
    int *cnt = calloc(maxValor + 1, sizeof(int));
    int jokers = 0;
    for (int i = 0; i < n; i++) {
        if (m[i].palo == wonder) continue;
        if (m[i].palo == joker) { jokers++; continue; }
        if (m[i].valor >= 1 && m[i].valor <= maxValor) cnt[m[i].valor]++;
    }
    int cuartetos = 0, rem3 = 0, rem2 = 0, rem1 = 0;
    for (int v = 1; v <= maxValor; v++) {
        cuartetos += cnt[v] / 4;
        int r = cnt[v] % 4;
        if (r == 3) rem3++; else if (r == 2) rem2++; else if (r == 1) rem1++;
    }
    int uso = jokers < rem3 ? jokers : rem3;
    cuartetos += uso; jokers -= uso;
    uso = (jokers / 2) < rem2 ? (jokers / 2) : rem2;
    cuartetos += uso; jokers -= uso * 2;
    uso = (jokers / 3) < rem1 ? (jokers / 3) : rem1;
    cuartetos += uso; jokers -= uso * 3;
    cuartetos += jokers / 4;
    free(cnt);
    return cuartetos;
}

// Cuenta las cartas estrictamente superiores a 'umbral' (los wonders cuentan siempre, los jokers no).
static int contarSuperioresMano(carta *m, int n, int umbral) {
    int c = 0;
    for (int i = 0; i < n; i++) {
        if (m[i].palo == wonder) c++;
        else if (m[i].palo != joker && m[i].valor > umbral) c++;
    }
    return c;
}

/**
 * Comprueba si una mano cumple todos los requisitos (usa contarParejas/Trios/Cuartetos/Superiores).
 * @param mano Array de cartas de la mano.
 * @param numCartas Tamaño de la mano.
 * @param b Configuración de la baraja.
 * @param reqs Array de requisitos.
 * @param numReqs Número de requisitos.
 * @return TRUE si la mano es legal y cumple todos los requisitos.
 */
boolean manoCumpleRequisitos(carta *mano, int numCartas, barajaConfig b, const requisitoMano *reqs, int numReqs) {
    if (!mano || !reqs || numReqs <= 0 || !manoValidaWonder(mano, numCartas)) return FALSE;
    int maxV = b.cartasPorPalo;
    for (int i = 0; i < numReqs; i++) {
        switch (reqs[i].tipo) {
            case REQ_CARTAS_DE_VALOR: {
                int c = 0;
                for (int j = 0; j < numCartas; j++)
                    if (mano[j].palo != joker && mano[j].palo != wonder && mano[j].valor == reqs[i].valor) c++;
                if (c < reqs[i].cantidad) return FALSE;
                break;
            }
            case REQ_JOKERS: {
                int c = 0;
                for (int j = 0; j < numCartas; j++) if (mano[j].palo == joker) c++;
                if (c < reqs[i].cantidad) return FALSE;
                break;
            }
            case REQ_WONDERS:
                if (contarWondersEnMano(mano, numCartas) < reqs[i].cantidad) return FALSE;
                break;
            case REQ_PAREJAS_MIN:
                if (contarParejasMano(mano, numCartas, maxV) < reqs[i].cantidad) return FALSE;
                break;
            case REQ_TRIOS_MIN:
                if (contarTriosMano(mano, numCartas, maxV) < reqs[i].cantidad) return FALSE;
                break;
            case REQ_CUARTETOS_MIN:
                if (contarCuartetosMano(mano, numCartas, maxV) < reqs[i].cantidad) return FALSE;
                break;
            case REQ_SUPERIORES_MIN:
                if (contarSuperioresMano(mano, numCartas, reqs[i].valor) < reqs[i].cantidad) return FALSE;
                break;
        }
    }
    return TRUE;
}

// Extrae una mano aleatoria de 'cartasMano' cartas mezclando parcialmente el mazo (Fisher-Yates).
static void repartirManoAleatoria(carta *mazo, int total, int cartasMano) {
    for (int k = 0; k < cartasMano && k < total; k++) {
        int j = k + rand() % (total - k);
        carta tmp = mazo[k]; mazo[k] = mazo[j]; mazo[j] = tmp;
    }
}

#define MAX_MANO_DP 24
#define MAX_VAL_DP 16

static int completarParejasConteo(int singles, int jokers) {
    int j = jokers, u = j < singles ? j : singles;
    return u + (j - u) / 2;
}

static int completarTriosConteo(int rem2, int rem1, int jokers) {
    int j = jokers, trios = 0, u;
    u = j < rem2 ? j : rem2; trios += u; j -= u;
    u = (j / 2) < rem1 ? (j / 2) : rem1; trios += u; j -= u * 2;
    return trios + j / 3;
}

static int completarCuartetosConteo(int rem3, int rem2, int rem1, int jokers) {
    int j = jokers, c = 0, u;
    u = j < rem3 ? j : rem3; c += u; j -= u;
    u = (j / 2) < rem2 ? (j / 2) : rem2; c += u; j -= u * 2;
    u = (j / 3) < rem1 ? (j / 3) : rem1; c += u; j -= u * 3;
    return c + j / 4;
}

/**
 * Probabilidad exacta (combinatoria) de al menos 'objetivo' grupos de tamaño 'tamGrupo'
 * (2=parejas, 3=tríos, 4=cuartetos) en una mano legal (max. 1 wonder).
 */
static double probGruposEnManoExacta(barajaConfig b, int cartasMano, int objetivo, int tamGrupo) {
    int V = b.cartasPorPalo, P = b.numPalos;
    if (V <= 0 || V >= MAX_VAL_DP || cartasMano <= 0 || cartasMano > MAX_MANO_DP || objetivo <= 0)
        return 0.0;
    double denom = manosLegalesTotales(b, cartasMano);
    if (denom <= 0.0) return 0.0;
    double favorable = 0.0;

    for (int w = 0; w <= 1 && w <= b.numWonders && w <= cartasMano; w++) {
        double pw = combinacionesD(b.numWonders, w);
        for (int j = 0; j <= b.numJokers && j <= cartasMano - w; j++) {
            int n = cartasMano - w - j;
            double pj = pw * combinacionesD(b.numJokers, j);

            if (tamGrupo == 2) {
                static double dp[MAX_MANO_DP + 1][MAX_VAL_DP + 1][MAX_MANO_DP / 2 + 1];
                static double ndp[MAX_MANO_DP + 1][MAX_VAL_DP + 1][MAX_MANO_DP / 2 + 1];
                for (int c = 0; c <= n; c++)
                    for (int s = 0; s <= V; s++)
                        for (int p = 0; p <= n / 2; p++) dp[c][s][p] = 0.0;
                dp[0][0][0] = 1.0;
                for (int v = 1; v <= V; v++) {
                    for (int c = 0; c <= n; c++)
                        for (int s = 0; s <= V; s++)
                            for (int p = 0; p <= n / 2; p++) ndp[c][s][p] = 0.0;
                    for (int c = 0; c <= n; c++)
                        for (int s = 0; s <= V; s++)
                            for (int p = 0; p <= n / 2; p++) {
                                if (dp[c][s][p] == 0.0) continue;
                                for (int nv = 0; nv <= P && c + nv <= n; nv++) {
                                    ndp[c + nv][s + (nv % 2)][p + nv / 2] +=
                                        dp[c][s][p] * combinacionesD(P, nv);
                                }
                            }
                    for (int c = 0; c <= n; c++)
                        for (int s = 0; s <= V; s++)
                            for (int p = 0; p <= n / 2; p++) dp[c][s][p] = ndp[c][s][p];
                }
                for (int s = 0; s <= V; s++)
                    for (int p = 0; p <= n / 2; p++)
                        if (p + completarParejasConteo(s, j) >= objetivo)
                            favorable += dp[n][s][p] * pj;
            } else if (tamGrupo == 3) {
                static double dp[MAX_MANO_DP + 1][MAX_VAL_DP + 1][MAX_VAL_DP + 1][MAX_MANO_DP / 3 + 1];
                static double ndp[MAX_MANO_DP + 1][MAX_VAL_DP + 1][MAX_VAL_DP + 1][MAX_MANO_DP / 3 + 1];
                for (int c = 0; c <= n; c++)
                    for (int r2 = 0; r2 <= V; r2++)
                        for (int r1 = 0; r1 <= V; r1++)
                            for (int t = 0; t <= n / 3; t++) dp[c][r2][r1][t] = 0.0;
                dp[0][0][0][0] = 1.0;
                for (int v = 1; v <= V; v++) {
                    for (int c = 0; c <= n; c++)
                        for (int r2 = 0; r2 <= V; r2++)
                            for (int r1 = 0; r1 <= V; r1++)
                                for (int t = 0; t <= n / 3; t++) ndp[c][r2][r1][t] = 0.0;
                    for (int c = 0; c <= n; c++)
                        for (int r2 = 0; r2 <= V; r2++)
                            for (int r1 = 0; r1 <= V; r1++)
                                for (int t = 0; t <= n / 3; t++) {
                                    if (dp[c][r2][r1][t] == 0.0) continue;
                                    for (int nv = 0; nv <= P && c + nv <= n; nv++) {
                                        int mod = nv % 3, nr2 = r2, nr1 = r1;
                                        if (mod == 2) nr2++; else if (mod == 1) nr1++;
                                        ndp[c + nv][nr2][nr1][t + nv / 3] +=
                                            dp[c][r2][r1][t] * combinacionesD(P, nv);
                                    }
                                }
                    for (int c = 0; c <= n; c++)
                        for (int r2 = 0; r2 <= V; r2++)
                            for (int r1 = 0; r1 <= V; r1++)
                                for (int t = 0; t <= n / 3; t++) dp[c][r2][r1][t] = ndp[c][r2][r1][t];
                }
                for (int r2 = 0; r2 <= V; r2++)
                    for (int r1 = 0; r1 <= V; r1++)
                        for (int t = 0; t <= n / 3; t++)
                            if (t + completarTriosConteo(r2, r1, j) >= objetivo)
                                favorable += dp[n][r2][r1][t] * pj;
            } else if (tamGrupo == 4) {
                static double dp[MAX_MANO_DP + 1][MAX_VAL_DP + 1][MAX_VAL_DP + 1][MAX_VAL_DP + 1][MAX_MANO_DP / 4 + 1];
                static double ndp[MAX_MANO_DP + 1][MAX_VAL_DP + 1][MAX_VAL_DP + 1][MAX_VAL_DP + 1][MAX_MANO_DP / 4 + 1];
                for (int c = 0; c <= n; c++)
                    for (int r3 = 0; r3 <= V; r3++)
                        for (int r2 = 0; r2 <= V; r2++)
                            for (int r1 = 0; r1 <= V; r1++)
                                for (int q = 0; q <= n / 4; q++) dp[c][r3][r2][r1][q] = 0.0;
                dp[0][0][0][0][0] = 1.0;
                for (int v = 1; v <= V; v++) {
                    for (int c = 0; c <= n; c++)
                        for (int r3 = 0; r3 <= V; r3++)
                            for (int r2 = 0; r2 <= V; r2++)
                                for (int r1 = 0; r1 <= V; r1++)
                                    for (int q = 0; q <= n / 4; q++) ndp[c][r3][r2][r1][q] = 0.0;
                    for (int c = 0; c <= n; c++)
                        for (int r3 = 0; r3 <= V; r3++)
                            for (int r2 = 0; r2 <= V; r2++)
                                for (int r1 = 0; r1 <= V; r1++)
                                    for (int q = 0; q <= n / 4; q++) {
                                        if (dp[c][r3][r2][r1][q] == 0.0) continue;
                                        for (int nv = 0; nv <= P && c + nv <= n; nv++) {
                                            int mod = nv % 4, nr3 = r3, nr2 = r2, nr1 = r1;
                                            if (mod == 3) nr3++; else if (mod == 2) nr2++; else if (mod == 1) nr1++;
                                            ndp[c + nv][nr3][nr2][nr1][q + nv / 4] +=
                                                dp[c][r3][r2][r1][q] * combinacionesD(P, nv);
                                        }
                                    }
                    for (int c = 0; c <= n; c++)
                        for (int r3 = 0; r3 <= V; r3++)
                            for (int r2 = 0; r2 <= V; r2++)
                                for (int r1 = 0; r1 <= V; r1++)
                                    for (int q = 0; q <= n / 4; q++) dp[c][r3][r2][r1][q] = ndp[c][r3][r2][r1][q];
                }
                for (int r3 = 0; r3 <= V; r3++)
                    for (int r2 = 0; r2 <= V; r2++)
                        for (int r1 = 0; r1 <= V; r1++)
                            for (int q = 0; q <= n / 4; q++)
                                if (q + completarCuartetosConteo(r3, r2, r1, j) >= objetivo)
                                    favorable += dp[n][r3][r2][r1][q] * pj;
            }
        }
    }
    return favorable / denom;
}

double probParejasEnManoExacta(barajaConfig b, int cartasMano, int parejasObjetivo) {
    return probGruposEnManoExacta(b, cartasMano, parejasObjetivo, 2);
}

double probTriosEnManoExacta(barajaConfig b, int cartasMano, int triosObjetivo) {
    return probGruposEnManoExacta(b, cartasMano, triosObjetivo, 3);
}

double probCuartetosEnManoExacta(barajaConfig b, int cartasMano, int cuartetosObjetivo) {
    return probGruposEnManoExacta(b, cartasMano, cuartetosObjetivo, 4);
}

/**
 * Probabilidad (Monte Carlo) de una mano que cumple todos los requisitos.
 * Usa manoCumpleRequisitos, que internamente llama a contarParejas/Trios/Cuartetos/Superiores.
 * @param iteraciones Número de simulaciones (<=0 usa ITER_MONTECARLO_DEF = 10 millones).
 */
double probManoMonteCarlo(barajaConfig b, int cartasMano, const requisitoMano *reqs, int numReqs, long iteraciones) {
    int total;
    carta *mazo = generarBarajaConfig(b, &total);
    if (!mazo || cartasMano <= 0 || cartasMano > total || !reqs || numReqs <= 0) { free(mazo); return 0.0; }
    if (iteraciones <= 0) iteraciones = ITER_MONTECARLO_DEF;
    sembrarUnaVez();
    long favorables = 0, validas = 0;
    for (long it = 0; it < iteraciones; it++) {
        repartirManoAleatoria(mazo, total, cartasMano);
        if (!manoValidaWonder(mazo, cartasMano)) continue;
        validas++;
        if (manoCumpleRequisitos(mazo, cartasMano, b, reqs, numReqs)) favorables++;
    }
    free(mazo);
    return validas > 0 ? (double)favorables / validas : 0.0;
}

double probParejasEnMano(barajaConfig b, int cartasMano, int parejasObjetivo, long iteraciones) {
    requisitoMano r = {REQ_PAREJAS_MIN, parejasObjetivo, 0};
    return probManoMonteCarlo(b, cartasMano, &r, 1, iteraciones);
}

double probTriosEnMano(barajaConfig b, int cartasMano, int triosObjetivo, long iteraciones) {
    requisitoMano r = {REQ_TRIOS_MIN, triosObjetivo, 0};
    return probManoMonteCarlo(b, cartasMano, &r, 1, iteraciones);
}

double probCuartetosEnMano(barajaConfig b, int cartasMano, int cuartetosObjetivo, long iteraciones) {
    requisitoMano r = {REQ_CUARTETOS_MIN, cuartetosObjetivo, 0};
    return probManoMonteCarlo(b, cartasMano, &r, 1, iteraciones);
}

double probCartasSuperioresEnMano(barajaConfig b, int cartasMano, int valorUmbral, int cuantasMin, long iteraciones) {
    requisitoMano r = {REQ_SUPERIORES_MIN, cuantasMin, valorUmbral};
    return probManoMonteCarlo(b, cartasMano, &r, 1, iteraciones);
}

/**
 * Probabilidad exacta (distribución hipergeométrica) de que una mano de 'cartasMano'
 * cartas contenga al menos 'cuantasMin' cartas superiores a 'valorUmbral'.
 * Los wonders cuentan siempre como superiores; los jokers nunca.
 * @param b Configuración de la baraja.
 * @param cartasMano Número de cartas de la mano.
 * @param valorUmbral Valor de referencia.
 * @param cuantasMin Número mínimo de cartas superiores buscado.
 * @return Probabilidad exacta entre 0 y 1.
 */
double probCartasSuperioresExacta(barajaConfig b, int cartasMano, int valorUmbral, int cuantasMin) {
    int total = b.numPalos * b.cartasPorPalo + b.numJokers + b.numWonders;
    if (total <= 0 || cartasMano <= 0 || cartasMano > total || cuantasMin <= 0) return 0.0;
    int superioresPorPalo = b.cartasPorPalo - valorUmbral;
    if (superioresPorPalo < 0) superioresPorPalo = 0;
    int supNorm = b.numPalos * superioresPorPalo;
    int infNorm = b.numPalos * valorUmbral;
    int otros = infNorm + b.numJokers; // cartas no-wonder que no son superiores normales
    double denom = manosLegalesTotales(b, cartasMano);
    if (denom == 0.0) return 0.0;
    double favorable = 0.0;
    // Mano sin wonder: elige s cartas superiores normales y el resto de 'otros'
    int sMax = cartasMano < supNorm ? cartasMano : supNorm;
    for (int s = cuantasMin; s <= sMax; s++)
        favorable += combinacionesD(supNorm, s) * combinacionesD(otros, cartasMano - s);
    // Mano con exactamente 1 wonder (cuenta como superior): 1 wonder + (s-1) superiores normales
    if (b.numWonders >= 1 && cartasMano >= 1) {
        int sMin = cuantasMin > 1 ? cuantasMin : 1;
        for (int s = sMin; s <= cartasMano; s++) {
            int normSup = s - 1;
            if (normSup < 0 || normSup > supNorm || cartasMano - s > otros) continue;
            favorable += b.numWonders * combinacionesD(supNorm, normSup)
                       * combinacionesD(otros, cartasMano - s);
        }
    }
    return favorable / denom;
}

/**
 * Probabilidad exacta de una mano que cumple todos los requisitos.
 * - Un solo requisito de parejas/tríos/cuartetos/superiores: delega en la función exacta correspondiente.
 * - Solo requisitos de composición (valor/jokers/wonders): combinatoria hipergeométrica.
 * - Mezcla de tipos no resoluble por combinatoria: delega en probManoMonteCarlo.
 */
double probManoExacta(barajaConfig b, int cartasMano, const requisitoMano *reqs, int numReqs) {
    if (!reqs || numReqs <= 0) return 0.0;

    if (numReqs == 1) {
        switch (reqs[0].tipo) {
            case REQ_PAREJAS_MIN:
                return probGruposEnManoExacta(b, cartasMano, reqs[0].cantidad, 2);
            case REQ_TRIOS_MIN:
                return probGruposEnManoExacta(b, cartasMano, reqs[0].cantidad, 3);
            case REQ_CUARTETOS_MIN:
                return probGruposEnManoExacta(b, cartasMano, reqs[0].cantidad, 4);
            case REQ_SUPERIORES_MIN:
                return probCartasSuperioresExacta(b, cartasMano, reqs[0].valor, reqs[0].cantidad);
            default: break;
        }
    }

    boolean soloComposicion = TRUE;
    for (int i = 0; i < numReqs; i++) {
        if (reqs[i].tipo != REQ_CARTAS_DE_VALOR && reqs[i].tipo != REQ_JOKERS && reqs[i].tipo != REQ_WONDERS) {
            soloComposicion = FALSE;
            break;
        }
    }
    if (!soloComposicion) return probManoMonteCarlo(b, cartasMano, reqs, numReqs, ITER_MONTECARLO_DEF);

    int total = b.numPalos * b.cartasPorPalo + b.numJokers + b.numWonders;
    if (total <= 0 || cartasMano <= 0 || cartasMano > total) return 0.0;

    int jokersDisp = b.numJokers;
    int wondersDisp = b.numWonders;
    int *valorDisp = calloc(b.cartasPorPalo + 1, sizeof(int));
    for (int v = 1; v <= b.cartasPorPalo; v++) valorDisp[v] = b.numPalos;

    int reqSum = 0, wondersReq = 0;
    double favorable = 1.0;

    for (int i = 0; i < numReqs; i++) {
        int k = reqs[i].cantidad;
        if (k < 0) { free(valorDisp); return 0.0; }
        reqSum += k;
        if (reqs[i].tipo == REQ_WONDERS) {
            wondersReq += k;
            if (k > wondersDisp) { free(valorDisp); return 0.0; }
            favorable *= combinacionesD(wondersDisp, k);
            wondersDisp -= k;
        } else if (reqs[i].tipo == REQ_JOKERS) {
            if (k > jokersDisp) { free(valorDisp); return 0.0; }
            favorable *= combinacionesD(jokersDisp, k);
            jokersDisp -= k;
        } else if (reqs[i].tipo == REQ_CARTAS_DE_VALOR) {
            int v = reqs[i].valor;
            if (v < 1 || v > b.cartasPorPalo || k > valorDisp[v]) { free(valorDisp); return 0.0; }
            favorable *= combinacionesD(valorDisp[v], k);
            valorDisp[v] -= k;
        } else {
            free(valorDisp);
            return probManoMonteCarlo(b, cartasMano, reqs, numReqs, ITER_MONTECARLO_DEF);
        }
    }
    free(valorDisp);

    if (wondersReq > 1 || reqSum > cartasMano) return 0.0;

    int restantes = cartasMano - reqSum;
    int restantesMazo = total - reqSum;
    int rellenoSinWonder = restantesMazo - wondersDisp;

    double formasRelleno;
    if (wondersReq == 1) {
        if (restantes > rellenoSinWonder) return 0.0;
        formasRelleno = combinacionesD(rellenoSinWonder, restantes);
    } else {
        formasRelleno = combinacionesD(rellenoSinWonder, restantes);
        if (wondersDisp >= 1 && restantes >= 1)
            formasRelleno += wondersDisp * combinacionesD(rellenoSinWonder, restantes - 1);
    }

    favorable *= formasRelleno;
    double denom = manosLegalesTotales(b, cartasMano);
    if (denom == 0.0) return 0.0;
    return favorable / denom;
}


/*****************************************************************************************************************/
/******************************************** CALCULADORA ELECTORAL **********************************************/
/*****************************************************************************************************************/

#define EPS_ELECTORAL 1e-12

static string duplicarStringElectoral(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s) + 1;
    string copia = malloc(n);
    if (copia) memcpy(copia, s, n);
    return copia;
}

static void quitarFinLineaElectoral(char *s) {
    if (!s) return;
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = '\0';
}

static string leerCadenaElectoral(const char *mensaje) {
    char buffer[256];
    printf("%s", mensaje);
    if (!fgets(buffer, sizeof(buffer), stdin)) return duplicarStringElectoral("");
    quitarFinLineaElectoral(buffer);
    return duplicarStringElectoral(buffer);
}

static int leerIntMinimoElectoral(const char *mensaje, int minimo) {
    int valor;
    do {
        valor = leerInt(0, (string)mensaje);
        if (valor < minimo) printf("El valor debe ser mayor o igual que %d.\n", minimo);
    } while (valor < minimo);
    return valor;
}

static double leerPorcentajeElectoral(const char *mensaje) {
    double valor;
    do {
        valor = leerDouble(0.0, (string)mensaje);
        if (valor < 0.0 || valor > 100.0) puts("El porcentaje debe estar entre 0 y 100.");
    } while (valor < 0.0 || valor > 100.0);
    return valor;
}

/**
 * Crea un país copiando el nombre y todas sus circunscripciones.
 * El objeto devuelto es propietario de toda su memoria.
 */
pais crearPais(string nombre, const circunscripcion *circunscripciones, int numCircunscripciones) {
    pais p = {NULL, NULL, 0};
    if (!nombre || !circunscripciones || numCircunscripciones <= 0) return p;

    p.nombre = duplicarStringElectoral(nombre);
    p.circunscripciones = calloc(numCircunscripciones, sizeof(circunscripcion));
    if (!p.nombre || !p.circunscripciones) {
        liberarPais(&p);
        return p;
    }

    p.numCircunscripciones = numCircunscripciones;
    for (int i = 0; i < numCircunscripciones; i++) {
        if (!circunscripciones[i].nombre || circunscripciones[i].numEscannos < 0) {
            liberarPais(&p);
            return p;
        }
        p.circunscripciones[i].nombre = duplicarStringElectoral(circunscripciones[i].nombre);
        p.circunscripciones[i].numEscannos = circunscripciones[i].numEscannos;
        if (!p.circunscripciones[i].nombre) {
            liberarPais(&p);
            return p;
        }
    }
    return p;
}

void liberarPais(pais *p) {
    if (!p) return;
    for (int i = 0; i < p->numCircunscripciones; i++) free(p->circunscripciones[i].nombre);
    free(p->circunscripciones);
    free(p->nombre);
    p->nombre = NULL;
    p->circunscripciones = NULL;
    p->numCircunscripciones = 0;
}

pais crearPaisPorTeclado(void) {
    pais resultado = {NULL, NULL, 0};
    string nombre = leerCadenaElectoral("Nombre del país: ");
    int n = leerIntMinimoElectoral("Número de circunscripciones: ", 1);
    circunscripcion *circunscripciones = calloc(n, sizeof(circunscripcion));
    if (!nombre || !circunscripciones) {
        free(nombre);
        free(circunscripciones);
        return resultado;
    }

    for (int i = 0; i < n; i++) {
        char mensaje[128];
        snprintf(mensaje, sizeof(mensaje), "Nombre de la circunscripción %d: ", i + 1);
        circunscripciones[i].nombre = leerCadenaElectoral(mensaje);
        snprintf(mensaje, sizeof(mensaje), "Escaños de %s: ", circunscripciones[i].nombre);
        circunscripciones[i].numEscannos = leerIntMinimoElectoral(mensaje, 0);
    }

    resultado = crearPais(nombre, circunscripciones, n);
    for (int i = 0; i < n; i++) free(circunscripciones[i].nombre);
    free(circunscripciones);
    free(nombre);
    return resultado;
}

static boolean divisoresElectoralesValidos(const double *divisores, int numDivisores,
                                           double incrementoUltimoDivisor) {
    if (!divisores || numDivisores <= 0 || incrementoUltimoDivisor <= 0.0) return FALSE;
    for (int i = 0; i < numDivisores; i++) {
        if (i == 0 && divisores[i] == 0.0) continue;
        if (divisores[i] <= 0.0 || (i > 0 && divisores[i] <= divisores[i - 1])) return FALSE;
    }
    return TRUE;
}

void establecerDivisoresNacionales(sistemaCalculoEscannos *calculo, const double *divisores,
                                   int numDivisores, double incrementoUltimoDivisor) {
    if (!calculo ||
        divisoresElectoralesValidos(divisores, numDivisores, incrementoUltimoDivisor) != TRUE)
        return;
    double *copia = malloc(numDivisores * sizeof(double));
    if (!copia) return;
    memcpy(copia, divisores, numDivisores * sizeof(double));
    free(calculo->divisoresNacionales);
    calculo->divisoresNacionales = copia;
    calculo->numDivisoresNacionales = numDivisores;
    calculo->incrementoUltimoDivisorNacional = incrementoUltimoDivisor;
}

sistemaCalculoEscannos crearSistemaCalculoEscannos(boolean aplicaCuota, boolean acumulaRestosNacionales,
                                                    const double *divisores, int numDivisores,
                                                    double incrementoUltimoDivisor) {
    sistemaCalculoEscannos calculo = {FALSE, FALSE, 0, NULL, 0, 0.0, NULL, 0, 0.0};
    if (divisoresElectoralesValidos(divisores, numDivisores, incrementoUltimoDivisor) != TRUE)
        return calculo;

    calculo.divisores = malloc(numDivisores * sizeof(double));
    if (!calculo.divisores) return calculo;
    memcpy(calculo.divisores, divisores, numDivisores * sizeof(double));
    calculo.aplicaCuota = aplicaCuota == TRUE ? TRUE : FALSE;
    calculo.acumulaRestosNacionales =
        calculo.aplicaCuota == TRUE && acumulaRestosNacionales == TRUE ? TRUE : FALSE;
    calculo.numDivisores = numDivisores;
    calculo.incrementoUltimoDivisor = incrementoUltimoDivisor;
    establecerDivisoresNacionales(&calculo, divisores, numDivisores, incrementoUltimoDivisor);
    if (!calculo.divisoresNacionales) {
        free(calculo.divisores);
        calculo.divisores = NULL;
        calculo.numDivisores = 0;
        calculo.incrementoUltimoDivisor = 0.0;
    }
    return calculo;
}

void establecerMinimoEscannosAcumulacion(sistemaCalculoEscannos *calculo, int minimoEscannos) {
    if (!calculo) return;
    calculo->minimoEscannosAcumulacion = minimoEscannos > 0 ? minimoEscannos : 0;
}

void liberarSistemaCalculoEscannos(sistemaCalculoEscannos *calculo) {
    if (!calculo) return;
    free(calculo->divisores);
    free(calculo->divisoresNacionales);
    calculo->divisores = NULL;
    calculo->divisoresNacionales = NULL;
    calculo->numDivisores = 0;
    calculo->numDivisoresNacionales = 0;
    calculo->incrementoUltimoDivisor = 0.0;
    calculo->incrementoUltimoDivisorNacional = 0.0;
    calculo->aplicaCuota = FALSE;
    calculo->acumulaRestosNacionales = FALSE;
    calculo->minimoEscannosAcumulacion = 0;
}

sistemaElectoral crearSistemaElectoral(pais p, int escannosTotales, double umbralCircunscripcion,
                                       double umbralNacional, sistemaCalculoEscannos calculo) {
    sistemaElectoral sistema;
    memset(&sistema, 0, sizeof(sistema));
    if (!p.nombre || !p.circunscripciones || p.numCircunscripciones <= 0 ||
        escannosTotales < 0 || umbralCircunscripcion < 0.0 || umbralCircunscripcion > 100.0 ||
        umbralNacional < 0.0 || umbralNacional > 100.0 ||
        !calculo.divisores || calculo.numDivisores <= 0 ||
        !calculo.divisoresNacionales || calculo.numDivisoresNacionales <= 0) return sistema;

    int sumaEscannos = 0;
    for (int i = 0; i < p.numCircunscripciones; i++) sumaEscannos += p.circunscripciones[i].numEscannos;
    if (escannosTotales < sumaEscannos) return sistema;

    sistema.pais = crearPais(p.nombre, p.circunscripciones, p.numCircunscripciones);
    sistema.calculo = crearSistemaCalculoEscannos(calculo.aplicaCuota, calculo.acumulaRestosNacionales,
                                                  calculo.divisores, calculo.numDivisores,
                                                  calculo.incrementoUltimoDivisor);
    establecerDivisoresNacionales(&sistema.calculo, calculo.divisoresNacionales,
                                  calculo.numDivisoresNacionales,
                                  calculo.incrementoUltimoDivisorNacional);
    establecerMinimoEscannosAcumulacion(&sistema.calculo, calculo.minimoEscannosAcumulacion);
    if (!sistema.pais.nombre || !sistema.calculo.divisores) {
        liberarSistemaElectoral(&sistema);
        return sistema;
    }
    sistema.escannosTotales = escannosTotales;
    sistema.umbralCircunscripcion = umbralCircunscripcion;
    sistema.umbralNacional = umbralNacional;
    return sistema;
}

void liberarSistemaElectoral(sistemaElectoral *sistema) {
    if (!sistema) return;
    liberarPais(&sistema->pais);
    liberarSistemaCalculoEscannos(&sistema->calculo);
    sistema->escannosTotales = 0;
    sistema->umbralCircunscripcion = 0.0;
    sistema->umbralNacional = 0.0;
}

static sistemaCalculoEscannos preguntarCalculoElectoral(void) {
    const char *opciones[] = {"dhondt", "saint-lague", "rollan", "hare"};
    string opcion = elegirOpcion("Sistema de reparto", opciones, 4);
    double dhondt[] = {1.0};
    double saintLague[] = {1.0};
    double rollan[] = {1.0, 2.0, 4.0, 6.0, 8.0, 10.0};
    boolean cuota = strcasecmp(opcion, "hare") == 0 ? TRUE : FALSE;
    boolean acumula = FALSE;
    int minimoEscannos = 0;

    if (cuota == TRUE) {
        acumula = yesOrNo("¿Acumular los votos sobrantes y repartirlos a nivel nacional? ");
        if (acumula == TRUE)
            minimoEscannos = leerIntMinimoElectoral(
                "Mínimo de escaños de la circunscripción para acumular sus restos (0 = todas): ", 0);
    }

    if (cuota == TRUE) {
        const char *restos[] = {"dhondt", "saint-lague", "rollan"};
        opcion = elegirOpcion("Divisores para los escaños sobrantes locales", restos, 3);
    }

    sistemaCalculoEscannos calculo;
    if (strcasecmp(opcion, "dhondt") == 0)
        calculo = crearSistemaCalculoEscannos(cuota, acumula, dhondt, 1, 1.0);
    else if (strcasecmp(opcion, "saint-lague") == 0)
        calculo = crearSistemaCalculoEscannos(cuota, acumula, saintLague, 1, 2.0);
    else
        calculo = crearSistemaCalculoEscannos(cuota, acumula, rollan, 6, 3.0);

    if (yesOrNo("¿Usar divisores distintos para los escaños nacionales? ") == TRUE) {
        const char *nacionales[] = {"dhondt", "saint-lague", "rollan"};
        string opcionNacional =
            elegirOpcion("Divisores para los escaños nacionales", nacionales, 3);
        if (strcasecmp(opcionNacional, "dhondt") == 0)
            establecerDivisoresNacionales(&calculo, dhondt, 1, 1.0);
        else if (strcasecmp(opcionNacional, "saint-lague") == 0)
            establecerDivisoresNacionales(&calculo, saintLague, 1, 2.0);
        else
            establecerDivisoresNacionales(&calculo, rollan, 6, 3.0);
    }
    establecerMinimoEscannosAcumulacion(&calculo, minimoEscannos);
    return calculo;
}

sistemaElectoral crearSistemaElectoralPorTeclado(pais p) {
    int suma = 0;
    for (int i = 0; i < p.numCircunscripciones; i++) suma += p.circunscripciones[i].numEscannos;
    int total;
    do {
        total = leerIntMinimoElectoral("Número total de escaños del sistema: ", 0);
        if (total < suma)
            printf("El total no puede ser menor que los %d escaños de las circunscripciones.\n", suma);
    } while (total < suma);

    sistemaCalculoEscannos calculo = preguntarCalculoElectoral();
    double umbralCirc = leerPorcentajeElectoral("Umbral porcentual de la circunscripción: ");
    double umbralNac = leerPorcentajeElectoral("Umbral porcentual nacional: ");
    sistemaElectoral sistema = crearSistemaElectoral(p, total, umbralCirc, umbralNac, calculo);
    liberarSistemaCalculoEscannos(&calculo);
    return sistema;
}


partidosPoliticos crearPartidosPoliticos(const string *nombres, int numPartidos) {
    partidosPoliticos partidos = {NULL, 0};
    if (!nombres || numPartidos <= 0) return partidos;
    partidos.partidos = calloc(numPartidos, sizeof(partidoPolitico));
    if (!partidos.partidos) return partidos;
    partidos.numPartidos = numPartidos;
    for (int i = 0; i < numPartidos; i++) {
        partidos.partidos[i].nombre = duplicarStringElectoral(nombres[i]);
        if (!partidos.partidos[i].nombre) {
            liberarPartidosPoliticos(&partidos);
            return partidos;
        }
    }
    return partidos;
}

partidosPoliticos crearPartidosPorTeclado(void) {
    partidosPoliticos partidos = {NULL, 0};
    int n = leerIntMinimoElectoral("Número de partidos políticos: ", 1);
    string *nombres = calloc(n, sizeof(string));
    if (!nombres) return partidos;
    for (int i = 0; i < n; i++) {
        char mensaje[128];
        snprintf(mensaje, sizeof(mensaje), "Nombre del partido %d: ", i + 1);
        nombres[i] = leerCadenaElectoral(mensaje);
    }
    partidos = crearPartidosPoliticos(nombres, n);
    for (int i = 0; i < n; i++) free(nombres[i]);
    free(nombres);
    return partidos;
}


void liberarPartidosPoliticos(partidosPoliticos *partidos) {
    if (!partidos) return;
    for (int i = 0; i < partidos->numPartidos; i++) free(partidos->partidos[i].nombre);
    free(partidos->partidos);
    partidos->partidos = NULL;
    partidos->numPartidos = 0;
}

matrizVotos crearMatrizVotos(int numPartidos, int numCircunscripciones, boolean sonPorcentajes) {
    matrizVotos matriz = {NULL, 0, 0, FALSE};
    if (numPartidos <= 0 || numCircunscripciones <= 0) return matriz;
    matriz.votos = calloc(numPartidos, sizeof(double*));
    if (!matriz.votos) return matriz;
    matriz.filas = numPartidos;
    matriz.columnas = numCircunscripciones;
    matriz.sonPorcentajes = sonPorcentajes == TRUE ? TRUE : FALSE;
    for (int i = 0; i < numPartidos; i++) {
        matriz.votos[i] = calloc(numCircunscripciones, sizeof(double));
        if (!matriz.votos[i]) {
            liberarMatrizVotos(&matriz);
            return matriz;
        }
    }
    return matriz;
}

void liberarMatrizVotos(matrizVotos *votos) {
    if (!votos) return;
    for (int i = 0; i < votos->filas; i++) free(votos->votos[i]);
    free(votos->votos);
    votos->votos = NULL;
    votos->filas = 0;
    votos->columnas = 0;
    votos->sonPorcentajes = FALSE;
}

matrizVotos crearMatrizVotosPorTeclado(const pais *p, const partidosPoliticos *partidos,
                                       boolean sonPorcentajes) {
    matrizVotos votos = {NULL, 0, 0, FALSE};
    if (!p || !partidos || p->numCircunscripciones <= 0 || partidos->numPartidos <= 0) return votos;
    votos = crearMatrizVotos(partidos->numPartidos, p->numCircunscripciones, sonPorcentajes);
    if (!votos.votos) return votos;

    for (int c = 0; c < p->numCircunscripciones; c++) {
        double suma;
        do {
            suma = 0.0;
            printf("\n%s:\n", p->circunscripciones[c].nombre);
            for (int i = 0; i < partidos->numPartidos; i++) {
                char mensaje[256];
                snprintf(mensaje, sizeof(mensaje), "  %s (%s): ", partidos->partidos[i].nombre,
                         sonPorcentajes == TRUE ? "porcentaje" : "votos");
                do {
                    votos.votos[i][c] = leerDouble(0.0, mensaje);
                    if (votos.votos[i][c] < 0.0) puts("Los votos no pueden ser negativos.");
                } while (votos.votos[i][c] < 0.0);
                suma += votos.votos[i][c];
            }
            if (sonPorcentajes == TRUE && suma > 100.0 + 1e-9)
                printf("Los porcentajes suman %.6f%%; no pueden superar el 100%%. Repita la circunscripción.\n", suma);
        } while (sonPorcentajes == TRUE && suma > 100.0 + 1e-9);
    }
    return votos;
}


static tipoMatriz crearRepartoElectoral(int filas, int columnas) {
    tipoMatriz reparto = {NULL, 0, 0};
    if (filas <= 0 || columnas <= 0) return reparto;
    reparto.matrix = calloc(filas, sizeof(int*));
    if (!reparto.matrix) return reparto;
    reparto.filas = filas;
    reparto.columnas = columnas;
    for (int i = 0; i < filas; i++) {
        reparto.matrix[i] = calloc(columnas, sizeof(int));
        if (!reparto.matrix[i]) {
            liberarRepartoEscannos(&reparto);
            return reparto;
        }
    }
    return reparto;
}

void liberarRepartoEscannos(tipoMatriz *reparto) {
    if (!reparto) return;
    for (int i = 0; i < reparto->filas; i++) free(reparto->matrix[i]);
    free(reparto->matrix);
    reparto->matrix = NULL;
    reparto->filas = 0;
    reparto->columnas = 0;
}

static double divisorElectoral(const sistemaCalculoEscannos *calculo, int escannosYaAsignados,
                               boolean repartoNacional) {
    const double *divisores = repartoNacional == TRUE
        ? calculo->divisoresNacionales : calculo->divisores;
    int numDivisores = repartoNacional == TRUE
        ? calculo->numDivisoresNacionales : calculo->numDivisores;
    double incremento = repartoNacional == TRUE
        ? calculo->incrementoUltimoDivisorNacional : calculo->incrementoUltimoDivisor;
    if (escannosYaAsignados < numDivisores)
        return divisores[escannosYaAsignados];
    return divisores[numDivisores - 1] +
           incremento * (escannosYaAsignados - numDivisores + 1);
}

static int elegirPartidoDivisorElectoral(const double *bases, const boolean *admitidos, int numPartidos,
                                        const int *asignados, const sistemaCalculoEscannos *calculo,
                                        boolean repartoNacional, double *cociente, double *divisor) {
    int ganador = -1;
    double mejorCociente = -1.0;
    double mejorBase = -1.0;
    double divisorGanador = 0.0;

    for (int i = 0; i < numPartidos; i++) {
        if (admitidos[i] != TRUE || bases[i] <= EPS_ELECTORAL) continue;
        double divisorActual = divisorElectoral(calculo, asignados[i], repartoNacional);
        double cocienteActual = divisorActual <= 0.0 ? HUGE_VAL : bases[i] / divisorActual;
        boolean actualInfinito = isinf(cocienteActual) ? TRUE : FALSE;
        boolean mejorInfinito = isinf(mejorCociente) ? TRUE : FALSE;
        boolean empate = FALSE;
        boolean supera = FALSE;
        if (actualInfinito == TRUE && mejorInfinito == TRUE) empate = TRUE;
        else if (actualInfinito != TRUE && mejorInfinito != TRUE &&
                 fabs(cocienteActual - mejorCociente) <= EPS_ELECTORAL) empate = TRUE;
        else if (actualInfinito == TRUE ||
                 (mejorInfinito != TRUE && cocienteActual > mejorCociente + EPS_ELECTORAL))
            supera = TRUE;
        if (ganador < 0 || supera == TRUE ||
            (empate == TRUE &&
             (bases[i] > mejorBase + EPS_ELECTORAL ||
              (fabs(bases[i] - mejorBase) <= EPS_ELECTORAL && i < ganador)))) {
            ganador = i;
            mejorCociente = cocienteActual;
            mejorBase = bases[i];
            divisorGanador = divisorActual;
        }
    }

    if (ganador >= 0) {
        if (cociente) *cociente = mejorCociente;
        if (divisor) *divisor = divisorGanador;
    }
    return ganador;
}

static int repartirPorDivisoresElectorales(const double *bases, const boolean *admitidos, int numPartidos,
                                           int numEscannos, const sistemaCalculoEscannos *calculo,
                                           int *asignados, const partidosPoliticos *partidos,
                                           const char *ambito, boolean repartoNacional,
                                           boolean detallado) {
    int repartidos = 0;
    if (detallado == TRUE && numEscannos > 0)
        printf("\nReparto por divisores - %s (%d escaños):\n", ambito, numEscannos);

    for (int asiento = 0; asiento < numEscannos; asiento++) {
        double cociente, divisor;
        int ganador = elegirPartidoDivisorElectoral(bases, admitidos, numPartidos, asignados,
                                                    calculo, repartoNacional, &cociente, &divisor);
        if (ganador < 0) break;
        asignados[ganador]++;
        repartidos++;
        if (detallado == TRUE)
            printf("%d- %s :%d  (base=%.6f, divisor=%.3f, cociente=%.6f)\n",
                   asiento + 1, partidos->partidos[ganador].nombre, asignados[ganador],
                   bases[ganador], divisor, cociente);
    }

    if (detallado == TRUE && numEscannos > 0) {
        int *fuera = calloc(numPartidos, sizeof(int));
        if (fuera) {
            memcpy(fuera, asignados, numPartidos * sizeof(int));
            for (int extra = 0; extra < 2; extra++) {
                double cociente, divisor;
                int ganador = elegirPartidoDivisorElectoral(bases, admitidos, numPartidos, fuera,
                                                            calculo, repartoNacional,
                                                            &cociente, &divisor);
                if (ganador < 0) break;
                fuera[ganador]++;
                printf("[FUERA] %d- %s :%d  (base=%.6f, divisor=%.3f, cociente=%.6f)\n",
                       repartidos + extra + 1, partidos->partidos[ganador].nombre, fuera[ganador],
                       bases[ganador], divisor, cociente);
            }
            free(fuera);
        }
    }
    return repartidos;
}

static boolean datosElectoralesValidos(const sistemaElectoral *sistema,
                                       const partidosPoliticos *partidos,
                                       const matrizVotos *votos) {
    if (!sistema || !partidos || !votos || !sistema->pais.circunscripciones ||
        !sistema->calculo.divisores || !sistema->calculo.divisoresNacionales ||
        !partidos->partidos || !votos->votos ||
        partidos->numPartidos <= 0 || votos->filas != partidos->numPartidos ||
        votos->columnas != sistema->pais.numCircunscripciones) return FALSE;
    for (int i = 0; i < votos->filas; i++) {
        if (!votos->votos[i]) return FALSE;
        for (int c = 0; c < votos->columnas; c++)
            if (votos->votos[i][c] < 0.0 || !isfinite(votos->votos[i][c])) return FALSE;
    }
    if (votos->sonPorcentajes == TRUE) {
        for (int c = 0; c < votos->columnas; c++) {
            double suma = 0.0;
            for (int i = 0; i < votos->filas; i++) suma += votos->votos[i][c];
            if (suma > 100.0 + 1e-9) return FALSE;
        }
    }
    return TRUE;
}

tipoMatriz calcularEscannos(const sistemaElectoral *sistema, const partidosPoliticos *partidos,
                            const matrizVotos *votos, boolean detallado) {
    tipoMatriz reparto = {NULL, 0, 0};
    if (datosElectoralesValidos(sistema, partidos, votos) != TRUE) return reparto;

    int np = partidos->numPartidos;
    int nc = sistema->pais.numCircunscripciones;
    reparto = crearRepartoElectoral(np, nc + 1);
    if (!reparto.matrix) return reparto;

    double *votosNacionales = calloc(np, sizeof(double));
    double *restosNacionales = calloc(np, sizeof(double));
    double *bases = calloc(np, sizeof(double));
    boolean *admitidosNacionales = calloc(np, sizeof(boolean));
    boolean *admitidos = calloc(np, sizeof(boolean));
    int *asignados = calloc(np, sizeof(int));
    if (!votosNacionales || !restosNacionales || !bases || !admitidosNacionales ||
        !admitidos || !asignados) {
        free(votosNacionales); free(restosNacionales); free(bases);
        free(admitidosNacionales); free(admitidos); free(asignados);
        liberarRepartoEscannos(&reparto);
        return reparto;
    }

    double totalNacional = votos->sonPorcentajes == TRUE ? 100.0 * nc : 0.0;
    for (int i = 0; i < np; i++)
        for (int c = 0; c < nc; c++) votosNacionales[i] += votos->votos[i][c];
    if (votos->sonPorcentajes != TRUE)
        for (int i = 0; i < np; i++) totalNacional += votosNacionales[i];
    for (int i = 0; i < np; i++) {
        double porcentaje = totalNacional > EPS_ELECTORAL ? 100.0 * votosNacionales[i] / totalNacional : 0.0;
        admitidosNacionales[i] =
            votosNacionales[i] > EPS_ELECTORAL && porcentaje + EPS_ELECTORAL >= sistema->umbralNacional
            ? TRUE : FALSE;
    }

    int escannosCircunscripciones = 0;
    int pendientesGlobales = 0;
    if (detallado == TRUE) {
        printf("\n================ REPARTO ELECTORAL DETALLADO ================\n");
        printf("Umbral de circunscripción: %.2f%% | Umbral nacional: %.2f%%\n",
               sistema->umbralCircunscripcion, sistema->umbralNacional);
    }

    for (int c = 0; c < nc; c++) {
        int escannos = sistema->pais.circunscripciones[c].numEscannos;
        escannosCircunscripciones += escannos;
        double totalCirc = votos->sonPorcentajes == TRUE ? 100.0 : 0.0;
        if (votos->sonPorcentajes != TRUE)
            for (int i = 0; i < np; i++) totalCirc += votos->votos[i][c];

        for (int i = 0; i < np; i++) {
            double porcentaje = totalCirc > EPS_ELECTORAL ? 100.0 * votos->votos[i][c] / totalCirc : 0.0;
            admitidos[i] = admitidosNacionales[i] == TRUE && votos->votos[i][c] > EPS_ELECTORAL &&
                           porcentaje + EPS_ELECTORAL >= sistema->umbralCircunscripcion ? TRUE : FALSE;
            bases[i] = votos->votos[i][c];
            asignados[i] = 0;
        }

        if (detallado == TRUE)
            printf("\n---------------- %s: %d escaños ----------------\n",
                   sistema->pais.circunscripciones[c].nombre, escannos);

        if (sistema->calculo.aplicaCuota == TRUE && escannos > 0 && totalCirc > EPS_ELECTORAL) {
            double cuota = totalCirc / escannos;
            int iniciales = 0;
            boolean acumulaCircunscripcion =
                sistema->calculo.acumulaRestosNacionales == TRUE &&
                (sistema->calculo.minimoEscannosAcumulacion <= 0 ||
                 escannos >= sistema->calculo.minimoEscannosAcumulacion)
                ? TRUE : FALSE;
            if (detallado == TRUE) {
                printf("Cuota Hare de la circunscripción: %.10f votos por escaño\n", cuota);
                printf("Destino de los restos: %s\n",
                       acumulaCircunscripcion == TRUE ? "acumulación nacional" : "reparto en la circunscripción");
            }
            for (int i = 0; i < np; i++) {
                double porcentaje = 100.0 * votos->votos[i][c] / totalCirc;
                double cuotaPartido = votos->votos[i][c] / cuota;
                int directos = admitidos[i] == TRUE ? (int)floor(votos->votos[i][c] / cuota + EPS_ELECTORAL) : 0;
                if (directos < 0) directos = 0;
                reparto.matrix[i][c] = directos;
                iniciales += directos;
                double resto = admitidos[i] == TRUE ? votos->votos[i][c] - directos * cuota : 0.0;
                if (resto < EPS_ELECTORAL) resto = 0.0;
                bases[i] = resto;
                if (acumulaCircunscripcion == TRUE) restosNacionales[i] += resto;
                if (detallado == TRUE) {
                    printf("  %-24s votos= %8.0f (%5.3f%%) cuota-partido=%5.3f "
                           "directos=%3d resto=%5.3f",
                           partidos->partidos[i].nombre, votos->votos[i][c], porcentaje,
                           cuotaPartido, directos, resto);
                    if (admitidos[i] != TRUE) {
                        printf("  [NO ADMISIBLE]\n");
                    } else if (acumulaCircunscripcion == TRUE) {
                        printf("  acumulado-nacional=%5.3f\n", restosNacionales[i]);
                    } else {
                        printf("  [RESTO LOCAL]\n");
                    }
                }
            }

            int restantes = escannos - iniciales;
            if (restantes < 0) restantes = 0;
            if (acumulaCircunscripcion == TRUE) {
                pendientesGlobales += restantes;
                if (detallado == TRUE)
                    printf("  %d escaños se acumulan para el reparto nacional de restos.\n", restantes);
            } else {
                memset(asignados, 0, np * sizeof(int));
                repartirPorDivisoresElectorales(bases, admitidos, np, restantes, &sistema->calculo,
                                                asignados, partidos,
                                                sistema->pais.circunscripciones[c].nombre,
                                                FALSE, detallado);
                for (int i = 0; i < np; i++) reparto.matrix[i][c] += asignados[i];
            }
        } else if (escannos > 0) {
            repartirPorDivisoresElectorales(bases, admitidos, np, escannos, &sistema->calculo,
                                            asignados, partidos,
                                            sistema->pais.circunscripciones[c].nombre,
                                            FALSE, detallado);
            for (int i = 0; i < np; i++) reparto.matrix[i][c] = asignados[i];
        }
    }

    int escannosFueraCircunscripciones = sistema->escannosTotales - escannosCircunscripciones;
    if (escannosFueraCircunscripciones < 0) escannosFueraCircunscripciones = 0;

    if (sistema->calculo.aplicaCuota == TRUE &&
        sistema->calculo.acumulaRestosNacionales == TRUE) {
        pendientesGlobales += escannosFueraCircunscripciones;
        if (detallado == TRUE) {
            printf("\n================ RESTOS ACUMULADOS ================\n");
            for (int i = 0; i < np; i++)
                printf("  %-24s %.6f\n", partidos->partidos[i].nombre, restosNacionales[i]);
            printf("Escaños pendientes acumulados: %d (%d adicionales no territoriales)\n",
                   pendientesGlobales, escannosFueraCircunscripciones);
        }
        memset(asignados, 0, np * sizeof(int));
        for (int i = 0; i < np; i++)
            admitidos[i] = admitidosNacionales[i] == TRUE && restosNacionales[i] > EPS_ELECTORAL ? TRUE : FALSE;
        repartirPorDivisoresElectorales(restosNacionales, admitidos, np, pendientesGlobales,
                                        &sistema->calculo, asignados, partidos,
                                        "restos nacionales", TRUE, detallado);
        for (int i = 0; i < np; i++) reparto.matrix[i][nc] = asignados[i];
    } else if (escannosFueraCircunscripciones > 0) {
        memset(asignados, 0, np * sizeof(int));
        repartirPorDivisoresElectorales(votosNacionales, admitidosNacionales, np,
                                        escannosFueraCircunscripciones, &sistema->calculo,
                                        asignados, partidos, "escaños nacionales", TRUE, detallado);
        for (int i = 0; i < np; i++) reparto.matrix[i][nc] = asignados[i];
    }

    free(votosNacionales);
    free(restosNacionales);
    free(bases);
    free(admitidosNacionales);
    free(admitidos);
    free(asignados);
    return reparto;
}

void mostrarRepartoEscannos(const sistemaElectoral *sistema, const partidosPoliticos *partidos,
                            tipoMatriz reparto) {
    if (!sistema || !partidos || !reparto.matrix ||
        reparto.filas != partidos->numPartidos ||
        reparto.columnas != sistema->pais.numCircunscripciones + 1) return;

    int nc = sistema->pais.numCircunscripciones;
    printf("\n================ RESULTADO ELECTORAL ================\n");
    for (int c = 0; c < nc; c++) {
        printf("\n%s (%d escaños):\n", sistema->pais.circunscripciones[c].nombre,
               sistema->pais.circunscripciones[c].numEscannos);
        for (int i = 0; i < partidos->numPartidos; i++)
            if (reparto.matrix[i][c] > 0)
                printf("  %-28s %d\n", partidos->partidos[i].nombre, reparto.matrix[i][c]);
    }

    int sumaNacional = 0;
    for (int i = 0; i < partidos->numPartidos; i++) sumaNacional += reparto.matrix[i][nc];
    if (sumaNacional > 0) {
        printf("\nReparto nacional (%d escaños):\n", sumaNacional);
        for (int i = 0; i < partidos->numPartidos; i++)
            if (reparto.matrix[i][nc] > 0)
                printf("  %-28s %d\n", partidos->partidos[i].nombre, reparto.matrix[i][nc]);
    }

    printf("\nTotales por partido:\n");
    int totalAsignado = 0;
    for (int i = 0; i < partidos->numPartidos; i++) {
        int total = 0;
        for (int c = 0; c <= nc; c++) total += reparto.matrix[i][c];
        totalAsignado += total;
        printf("  %-28s %d\n", partidos->partidos[i].nombre, total);
    }
    printf("  %-28s %d de %d\n", "TOTAL ASIGNADO", totalAsignado, sistema->escannosTotales);
    if (totalAsignado < sistema->escannosTotales)
        printf("Aviso: %d escaños no pudieron asignarse porque no había candidaturas admitidas con votos.\n",
               sistema->escannosTotales - totalAsignado);
}

void calculadoraElectoral(void) {
    sistemaElectoral sistema;
    if (yesOrNo("¿Usar una configuración territorial de España? ") == TRUE) {
        sistema = crearPaisEspanna();
    } else {
        pais p = crearPaisPorTeclado();
        sistema = crearSistemaElectoralPorTeclado(p);
        liberarPais(&p);
    }
    if (!sistema.pais.nombre) {
        puts("No se pudo crear el sistema electoral.");
        return;
    }

    partidosPoliticos partidos;
    matrizVotos votos;
    if (strcmp(sistema.pais.nombre, "España") == 0 &&
        yesOrNo("¿Usar uno de los conjuntos de partidos y votos incluidos? ") == TRUE) {
        const char *elecciones[] = {
            "2026", "2023", "noviembre-2019", "abril-2019",
            "2016", "2015", "2011", "2008"
        };
        string eleccion = elegirOpcion("Conjunto de votos", elecciones, 8);
        partidos = crearPartidosEleccionEspanna(eleccion);
        votos = crearVotosEleccionEspanna(&sistema.pais, eleccion);
    } else {
        partidos = crearPartidosPorTeclado();
        boolean porcentajes = yesOrNo("¿Introducir porcentajes en vez de cantidades absolutas de votos? ");
        votos = crearMatrizVotosPorTeclado(&sistema.pais, &partidos, porcentajes);
    }

    boolean detallado = yesOrNo("¿Mostrar el reparto detallado escaño a escaño? ");
    tipoMatriz reparto = calcularEscannos(&sistema, &partidos, &votos, detallado);
    if (!reparto.matrix) {
        puts("No se pudo calcular el reparto: revise el sistema y la matriz de votos.");
    } else {
        mostrarRepartoEscannos(&sistema, &partidos, reparto);
    }

    liberarRepartoEscannos(&reparto);
    liberarMatrizVotos(&votos);
    liberarPartidosPoliticos(&partidos);
    liberarSistemaElectoral(&sistema);
}


/*****************************************************************************************************************/
/************************ DATOS Y FACILIDADES ELECTORALES ESPECÍFICAS DE ESPAÑA **********************************/
/*****************************************************************************************************************/
/* Fuente: Ministerio del Interior.
 * 2026 guarda la urna del 29 de noviembre más el voto CERA publicado hasta el 8 de diciembre,
 * tomado como resultado final. EH Bildu en Navarra suma 85558 votos de urna: la tabla provincial dejaba esa
 * celda vacía y el escrutinio de la provincia la completa.
 * Los demás conjuntos son resultados definitivos. Cada matriz guarda solo votos provinciales.
 * Entran las candidaturas que alcanzaron al menos un 1,5 % en alguna provincia.
 */

#define NUM_PROVINCIAS_ESPANNA 52

#define NUM_PARTIDOS_2026 18
static const char *const NOMBRES_2026[] = {
    "PP", "PSOE", "VOX", "Frente Amplio", "SALF", "ERC", "JxCat", "EH Bildu", "PNV", "BNG", "CCa", "Compromís", "Adelante Andalucía", "UPC", "UPN-PP", "Geroa Bai", "Teruel Existe", "Soria Ya"
};
static const unsigned int VOTOS_2026[NUM_PARTIDOS_2026][NUM_PROVINCIAS_ESPANNA] = {
    {
        99140, 374685, 147812, 41075, 225772, 46467, 165288, 206894, 557191, 104829, 89703, 96273, 243087,
        166238, 117938, 130827, 184571, 310265, 47316, 49894, 50269, 203418, 59291, 103287, 49407, 145634,
        116763, 37956, 104669, 1695974, 335284, 354007, 1226, 100846, 44093, 178195, 245592, 76271, 102460,
        177406, 41757, 398405, 23794, 69946, 29091, 166392, 534102, 151515, 48344, 214191, 20501, 15368
    },
    {
        78211, 287227, 105570, 60602, 219514, 30653, 159849, 165646, 966010, 207958, 78576, 97049, 196781,
        133182, 104529, 100872, 140102, 206064, 42230, 113793, 115384, 175310, 52797, 97525, 45118, 136908,
        108097, 61440, 62881, 1067330, 223195, 232620, 126966, 58686, 35887, 183235, 199724, 71984, 65908,
        178164, 30620, 359476, 17191, 131612, 26407, 140454, 429336, 114075, 35841, 158876, 17389, 20144
    },
    {
        50768, 217032, 98954, 10632, 118505, 20561, 70863, 121425, 328180, 25883, 38309, 43715, 150531,
        63681, 70908, 60371, 89674, 61875, 24004, 12109, 49119, 122352, 37405, 61988, 21930, 80313,
        50074, 22493, 12128, 683795, 204825, 218639, 32479, 12388, 17579, 121091, 44550, 34350, 37955,
        114649, 16978, 209966, 6107, 65835, 15245, 104622, 318582, 55915, 18601, 111500, 6978, 3701
    },
    {
        5808, 0, 5207, 5209, 72400, 1892, 9473, 76609, 312642, 19310, 6593, 5268, 14768,
        9612, 0, 7259, 17172, 12507, 2187, 9706, 16773, 13363, 6020, 5188, 7844, 8009,
        6045, 5517, 1550, 520538, 26617, 32263, 13789, 1312, 2102, 0, 13161, 4387, 3843,
        0, 2636, 38043, 753, 19167, 0, 12093, 0, 9669, 1830, 77803, 0, 0
    },
    {
        3318, 23405, 7914, 1484, 6208, 1213, 6159, 16065, 53423, 0, 2781, 3176, 21244,
        0, 7287, 0, 10362, 5735, 1333, 0, 0, 11504, 3721, 7620, 1684, 6429,
        3053, 0, 1311, 62033, 25630, 18881, 3019, 1249, 1157, 18102, 6114, 1901, 2100,
        16137, 1108, 32498, 357, 9321, 947, 8103, 33280, 3778, 1166, 8584, 301, 423
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 626209, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 81890, 0, 0, 0, 0, 0,
        0, 51967, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 95703, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 282308, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 70905, 0, 0, 0, 0, 0,
        0, 34823, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 40859, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 54443, 0, 0, 0, 0, 0, 205150, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 172309, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 85968, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 26873, 0, 0, 0, 0, 0, 150991, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 81306, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 136945, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 24599, 0, 0, 0, 0, 22687, 0, 0, 106484, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 69624, 0, 0, 0,
        61740, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 101615, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 40258, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 255859, 0, 0, 0, 0, 0
    },
    {
        0, 0, 8110, 0, 0, 0, 0, 0, 0, 0, 0, 0, 118026,
        0, 0, 0, 49048, 0, 0, 0, 0, 46481, 0, 21972, 0, 14798,
        0, 0, 0, 0, 103562, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 181034, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 47309, 0, 0, 0,
        30048, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 118540, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 6090, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 6902, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 4248, 0, 0, 0, 0, 0, 0, 0, 0, 0
    }
};
/* CERA de 2026: escrutinio general publicado hasta el 8 de diciembre, tomado como final.
 * PSOE y PP están en 42 provincias. En otras ocho (Huelva, Sevilla, Jaén, Tarragona,
 * Ciudad Real, Guadalajara, Toledo y Las Palmas) solo se conoce el total de los dos partidos,
 * 10013 del PSOE y 5560 del PP, sin provincia. Soria y Valladolid no tienen cifra publicada.
 * El resto de candidaturas solo entra donde un medio publicó el recuento.
 */

static const unsigned int CERA_2026[NUM_PARTIDOS_2026][NUM_PROVINCIAS_ESPANNA] = {
    {
        382, 1941, 815, 336, 4902, 379, 559, 1166, 6297, 1573, 872, 565, 1198,
        2043, 432, 0, 796, 5436, 142, 1230, 391, 1709, 0, 0, 349, 0,
        1608, 446, 1862, 35521, 2538, 1484, 1226, 4071, 340, 0, 5041, 617, 1193,
        2391, 216, 0, 0, 0, 108, 0, 2567, 0, 620, 1652, 94, 60
    },
    {
        771, 3505, 1734, 632, 4663, 664, 946, 2276, 14253, 1963, 1194, 1002, 1576,
        1893, 1499, 0, 1153, 4635, 298, 2147, 2262, 2522, 0, 0, 761, 0,
        2013, 1196, 1613, 22689, 3436, 3008, 1448, 2179, 475, 0, 3900, 914, 1631,
        1461, 358, 0, 0, 0, 269, 0, 3651, 0, 823, 2322, 168, 154
    },
    {
        212, 1422, 628, 0, 2701, 0, 0, 798, 0, 675, 490, 0, 750,
        893, 0, 0, 437, 2101, 87, 507, 0, 1071, 0, 0, 0, 0,
        841, 0, 681, 14315, 0, 1100, 457, 1323, 153, 0, 1922, 278, 531,
        0, 111, 0, 0, 0, 49, 0, 1510, 0, 0, 767, 57, 20
    },
    {
        0, 0, 79, 147, 904, 0, 0, 470, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 209, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 6641, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 720, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 5197, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 552, 0, 0, 0, 0, 0,
        0, 500, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 264, 0, 0, 0, 0, 0, 1133, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 1782, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 410, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 147, 0, 0, 0, 0, 0, 1077, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 879, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 1580, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 315, 0, 0, 0, 0, 405, 0, 0, 1343, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        2298, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 2005, 0, 0, 0, 0, 0
    },
    {
        0, 0, 103, 0, 0, 0, 0, 0, 0, 0, 0, 0, 738,
        0, 0, 0, 333, 0, 0, 0, 0, 430, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    }
};

#define NUM_PARTIDOS_2023 17
static const char *const NOMBRES_2023[] = {
    "PP", "PSOE", "VOX", "Sumar", "ERC", "JxCat", "EH Bildu", "PNV", "BNG", "CCa", "Nueva Canarias", "UPN", "Geroa Bai", "CUP", "Existe", "UPL", "CpM"
};
static const unsigned int VOTOS_2023[NUM_PARTIDOS_2023][NUM_PROVINCIAS_ESPANNA] = {
    {
        88299, 330293, 131524, 30212, 212816, 42369, 148068, 179303, 367519, 70533, 82329, 89633, 221703,
        147326, 108302, 114709, 169976, 292272, 45255, 32721, 31341, 185996, 51195, 93565, 45783, 137617,
        101605, 23699, 99769, 1463183, 302000, 307972, 57134, 93182, 40709, 136857, 227658, 79715, 93318,
        174770, 39894, 353663, 18895, 51061, 26586, 146533, 483469, 129170, 46196, 186776, 12918, 13446
    },
    {
        76322, 287737, 93282, 46775, 205049, 26828, 153473, 151786, 952347, 157448, 69775, 91692, 211200,
        116596, 100530, 100102, 144080, 190897, 42528, 87709, 93448, 165862, 46479, 92326, 40307, 133819,
        92578, 54414, 60163, 1004599, 239172, 189210, 93553, 56035, 33613, 175671, 179737, 62322, 60718,
        165590, 27113, 387760, 14966, 121126, 22226, 126072, 461353, 103596, 33601, 159858, 11332, 6943
    },
    {
        36750, 146133, 68364, 6573, 74571, 15068, 53492, 76547, 201775, 16069, 25858, 32076, 96720,
        49243, 48913, 46046, 62526, 34410, 17700, 7877, 22706, 81080, 27126, 37572, 15155, 54400,
        35451, 12560, 8643, 506164, 129758, 163124, 19491, 9080, 12504, 77343, 27539, 17056, 29203,
        0, 12510, 141087, 4978, 38039, 9932, 76044, 218657, 47948, 13652, 79376, 7752, 4359
    },
    {
        15834, 115787, 21485, 21561, 88630, 5027, 26778, 83487, 405993, 66592, 17508, 16354, 82115,
        29713, 44187, 17405, 61594, 82618, 6325, 40081, 35344, 58567, 12907, 26752, 13774, 29461,
        18577, 14561, 10287, 557780, 96652, 71578, 43922, 10171, 5877, 54369, 75615, 11470, 11012,
        53632, 7137, 148745, 1711, 41719, 4126, 31876, 242839, 28049, 5839, 69925, 821, 827
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 328697, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 47531, 0, 0, 0, 0, 0,
        0, 34331, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 55461, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 258159, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 63251, 0, 0, 0, 0, 0,
        0, 33228, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 40791, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 32987, 0, 0, 0, 0, 0, 125867, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 117321, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 58954, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 28075, 0, 0, 0, 0, 0, 164188, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 85026, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 67653, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 17197, 0, 0, 0, 0, 15317, 0, 0, 53828, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 33558, 0, 0, 0,
        82805, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 42430, 0, 0, 0,
        3165, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 52188, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 9938, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 67266, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 18229, 0, 0, 0, 0, 0,
        0, 5449, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 8700, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1312, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 11348, 0, 0, 0, 0, 7780, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        22675, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 526, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1298
    },
};

#define NUM_PARTIDOS_2019_11 20
static const char *const NOMBRES_2019_11[] = {
    "PSOE", "PP", "VOX", "Podemos/IU", "Ciudadanos", "ERC", "JxCat", "CUP", "EH Bildu", "PNV", "BNG", "CCa", "PRC", "Navarra Suma", "Más País/Compromís", "MÉS", "Geroa Bai", "Existe", "MDyC", "CpM"
};
static const unsigned int VOTOS_2019_11[NUM_PARTIDOS_2019_11][NUM_PROVINCIAS_ESPANNA] = {
    {
        69848, 240202, 89295, 37488, 186211, 24474, 142312, 115567, 638319, 120566, 64182, 85135, 188271,
        76028, 84078, 92046, 146761, 184178, 40670, 69342, 52723, 160190, 41167, 91656, 38101, 141737,
        87896, 29983, 57537, 957401, 226831, 177154, 83734, 56934, 31847, 141078, 166377, 57485, 57481,
        132518, 25233, 380385, 16043, 73641, 18934, 116282, 375879, 94384, 32747, 158326, 10455, 5087
    },
    {
        58835, 207310, 78072, 25506, 129945, 32527, 92742, 103722, 225645, 55621, 61228, 61527, 111089,
        84583, 70176, 74835, 99999, 187127, 33721, 23619, 17449, 105192, 30443, 49452, 29804, 82055,
        74672, 14697, 68530, 887474, 163177, 189500, 0, 67580, 34195, 103375, 151961, 56450, 67715,
        93434, 28057, 188166, 15247, 29923, 17520, 94378, 306929, 91857, 33495, 119909, 7439, 9136
    },
    {
        44306, 167395, 80714, 6421, 88788, 17313, 64016, 77520, 184715, 15284, 29579, 35807, 131205,
        48827, 54849, 56050, 82534, 50325, 20108, 7274, 18489, 99928, 31683, 52485, 17237, 71950,
        40884, 9312, 14652, 653476, 162280, 199829, 19440, 13285, 13816, 64515, 38119, 18908, 34929,
        53491, 14569, 188813, 6264, 31124, 9346, 86049, 245890, 56353, 17036, 92353, 11752, 5692
    },
        {
        20771, 108533, 24400, 28186, 89301, 6059, 33971, 82225, 452482, 97125, 22058, 20101, 93541,
        28376, 39251, 22250, 64769, 77069, 7529, 57363, 33710, 59331, 14897, 30389, 14035, 35962,
        27478, 16337, 16548, 463629, 97801, 63461, 55498, 13573, 7746, 74648, 81041, 16273, 13608,
        64613, 7901, 153435, 3517, 46644, 3982, 34837, 191812, 34313, 7001, 57875, 1300, 809
    },
        {
        15947, 69143, 22835, 2526, 37374, 6119, 29520, 33451, 174124, 6929, 16214, 15533, 55490,
        15609, 20302, 18337, 36229, 28469, 5094, 3824, 13869, 37772, 10169, 18382, 9244, 24816,
        16731, 7128, 5811, 323076, 66995, 53201, 0, 6397, 5937, 28018, 23984, 11673, 16886,
        22979, 6861, 83575, 2670, 22814, 3732, 24871, 106820, 26947, 6835, 47001, 1138, 917
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 618909, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 91932, 0, 0, 0, 0, 0,
        0, 65236, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 98782, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 343931, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 88060, 0, 0, 0, 0, 0,
        0, 46773, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 51461, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 179041, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 31703, 0, 0, 0, 0, 0,
        0, 14098, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 22129, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 27453, 0, 0, 0, 0, 0, 94669, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 98951, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 56548, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 40262, 0, 0, 0, 0, 0, 221979, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 116761, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 58135, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 12940, 0, 0, 0, 0, 10256, 0, 0, 39125, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 48028, 0, 0, 0,
        76261, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        68830, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 99078, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 35612, 0, 0, 12732, 0, 0, 10652, 41826, 8542, 0, 0, 11316,
        0, 18140, 0, 0, 12619, 0, 0, 0, 8629, 0, 0, 0, 0,
        0, 0, 0, 201389, 14112, 13439, 0, 0, 0, 8389, 10207, 0, 0,
        6583, 0, 22388, 0, 0, 0, 0, 122535, 0, 0, 23196, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 18295, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 12709, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 19761, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 819, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8955
    },
};

#define NUM_PARTIDOS_2019_04 21
static const char *const NOMBRES_2019_04[] = {
    "PSOE", "PP", "VOX", "Podemos/IU", "Ciudadanos", "ERC", "JxCat", "Front Republicà", "EH Bildu", "PNV", "BNG", "CCa", "Nueva Canarias", "Compromís", "PRC", "Navarra Suma", "MÉS", "Geroa Bai", "El Pi", "PACMA", "CpM"
};
static const unsigned int VOTOS_2019_04[NUM_PARTIDOS_2019_04][NUM_PROVINCIAS_ESPANNA] = {
        {
        75005, 259404, 98924, 39722, 207586, 26503, 157164, 136698, 769548, 136547, 64287, 93016, 210131,
        90534, 92379, 100720, 163000, 212665, 42654, 77720, 65422, 177478, 42521, 97766, 41354, 152932,
        95536, 37637, 66441, 1031534, 251908, 190540, 94551, 63304, 33209, 154342, 185785, 57307, 59331,
        141132, 26088, 416543, 16513, 89650, 25629, 123561, 394703, 97244, 34628, 173557, 13800, 6989
    },
    {
        51817, 179056, 73952, 24385, 112180, 32001, 83278, 87352, 155935, 49859, 53926, 57195, 99394,
        77902, 63756, 69559, 89203, 172799, 31997, 20797, 12377, 96588, 28618, 44909, 25149, 75885,
        68530, 11153, 67191, 705119, 144562, 180163, 0, 67020, 31332, 88313, 144290, 47947, 60154,
        76491, 24853, 162891, 13887, 21376, 18566, 87134, 255868, 78433, 32750, 99527, 8147, 8087
    },
    {
        33948, 115249, 62648, 5608, 72018, 14623, 44890, 58567, 112019, 15839, 24382, 25903, 87438,
        40139, 37551, 40313, 56919, 38187, 16755, 6783, 10715, 73914, 23501, 33920, 13389, 46934,
        33653, 6005, 11450, 524176, 114199, 143234, 17771, 9984, 12407, 38229, 27426, 16255, 26631,
        31385, 11468, 136949, 4866, 20105, 8336, 66927, 170070, 45965, 12887, 70663, 9092, 5807
    },
        {
        24855, 127615, 28934, 31469, 107426, 7730, 38252, 92477, 509016, 121740, 27436, 24292, 110807,
        36784, 43656, 26952, 70427, 100019, 9482, 71296, 36947, 71466, 17524, 34396, 17151, 40880,
        35103, 18723, 20282, 613911, 118537, 80053, 68393, 17213, 9787, 91216, 100547, 21331, 16575,
        75695, 8931, 179497, 4481, 50979, 8224, 41934, 211527, 39305, 9187, 77555, 1838, 1292
    },
        {
        43835, 177691, 56268, 7082, 104688, 19102, 75583, 90340, 373820, 21392, 43533, 42452, 131567,
        54361, 51017, 50733, 79978, 81677, 16467, 11892, 34009, 90935, 26817, 44842, 24568, 61413,
        50945, 19150, 17812, 792203, 159316, 150289, 0, 20689, 16843, 84015, 63867, 32181, 43580,
        71667, 18460, 187243, 8501, 52395, 15357, 69678, 254360, 67775, 18729, 115651, 4546, 4351
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 716714, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 114031, 0, 0, 0, 0, 0,
        0, 75760, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 113887, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 316904, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 85863, 0, 0, 0, 0, 0,
        0, 46781, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 51239, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 84945, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 14434, 0, 0, 0, 0, 0,
        0, 6194, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 8234, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 24747, 0, 0, 0, 0, 0, 91771, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 96364, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 46765, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 40300, 0, 0, 0, 0, 0, 235916, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 119668, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 45095, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 9658, 0, 0, 0, 0, 7548, 0, 0, 32132, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 34853, 0, 0, 0,
        102811, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 36225, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 31030, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 16713, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 126078, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        52266, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 107619, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 25191, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 22309, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 11692, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        2205, 12982, 3452, 1869, 6670, 673, 2938, 8864, 50505, 6187, 1981, 1724, 11079,
        3049, 3381, 2360, 4946, 7176, 776, 3171, 5112, 5804, 1816, 3182, 1013, 3369,
        2338, 2089, 1602, 50909, 15122, 10611, 3325, 1576, 799, 8669, 6859, 1394, 1370,
        9157, 611, 15073, 263, 6189, 452, 3931, 20923, 2699, 585, 5469, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6857
    },
};

#define NUM_PARTIDOS_2016 13
static const char *const NOMBRES_2016[] = {
    "PP", "PSOE", "Podemos/IU", "Ciudadanos", "ERC", "CDC", "EH Bildu", "PNV", "BNG", "CCa", "Geroa Bai", "PACMA", "SI"
};
static const unsigned int VOTOS_2016[NUM_PARTIDOS_2016][NUM_PROVINCIAS_ESPANNA] = {
    {
        89717, 329628, 131801, 34276, 209632, 50931, 149603, 163045, 357759, 78965, 88785, 95419, 198876,
        140252, 106746, 121622, 153750, 257855, 53004, 35312, 31035, 172721, 52047, 81959, 42332, 131234,
        112723, 24503, 91516, 1325665, 256033, 333109, 106976, 92539, 45965, 170316, 208921, 73708, 97672,
        163129, 40172, 299884, 22264, 51241, 30913, 159521, 482855, 132026, 52555, 179211, 15991, 13522
    },
    {
        59617, 187484, 84988, 26381, 147920, 19277, 133392, 93363, 444812, 86425, 45724, 78767, 175498,
        79407, 66062, 81728, 139281, 139973, 34426, 51449, 38558, 151445, 30282, 88100, 29915, 138612,
        73681, 22533, 45796, 678340, 201444, 144937, 58173, 43429, 24751, 119351, 118816, 42010, 43252,
        101120, 19014, 347470, 12762, 53967, 19724, 97733, 285732, 71780, 26045, 125321, 6974, 6805
    },
    {
        33509, 193263, 40578, 51827, 141845, 12527, 47182, 118082, 694315, 179347, 35705, 33164, 130643,
        59845, 72281, 37510, 85058, 148566, 15263, 104566, 53277, 86975, 23884, 40023, 22430, 53239,
        49484, 30182, 32752, 737885, 140829, 103522, 94972, 29136, 15077, 113256, 137088, 28772, 25441,
        85178, 13440, 214663, 7599, 75328, 12558, 53994, 394227, 51637, 15403, 104199, 3345, 2667
    },
        {
        31976, 138517, 41897, 8372, 74961, 14096, 40417, 67700, 305075, 20685, 30361, 24343, 88029,
        48626, 44121, 33126, 55248, 60347, 10868, 11683, 23748, 66000, 21586, 28685, 17934, 38884,
        35870, 12592, 13343, 616503, 121294, 111961, 20505, 13133, 12428, 65172, 48302, 24180, 31878,
        52576, 13595, 138086, 5679, 39082, 9871, 47705, 205489, 49283, 12423, 86434, 3549, 3352
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 438126, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 80824, 0, 0, 0, 0, 0,
        0, 45525, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 67759, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 323824, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 71453, 0, 0, 0, 0, 0,
        0, 40985, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 47226, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 15858, 0, 0, 0, 0, 0, 67653, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 69828, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 31374, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 26703, 0, 0, 0, 0, 0, 175296, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 85015, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 19343, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 5009, 0, 0, 0, 0, 4107, 0, 0, 16793, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 17982, 0, 0, 0,
        60271, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 14343, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        1985, 10632, 2689, 1657, 6398, 610, 2766, 7266, 47660, 4865, 1782, 1690, 9719,
        3369, 2985, 2334, 4234, 6857, 785, 2788, 4627, 5228, 1349, 2850, 909, 3238,
        2184, 1930, 1939, 39117, 11523, 8209, 2757, 1671, 761, 6730, 6497, 1350, 1359,
        8243, 612, 13389, 260, 5680, 402, 3386, 18994, 2225, 537, 5025, 333, 317
    },
    {
        0, 0, 0, 0, 0, 0, 0, 7418, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
};

#define NUM_PARTIDOS_2015 13
static const char *const NOMBRES_2015[] = {
    "PP", "PSOE", "Podemos/IU", "Ciudadanos", "ERC", "Democràcia i Llibertat", "EH Bildu", "PNV", "BNG", "CCa", "MÉS", "Geroa Bai", "El Pi"
};
static const unsigned int VOTOS_2015[NUM_PARTIDOS_2015][NUM_PROVINCIAS_ESPANNA] = {
    {
        85241, 297083, 117635, 33683, 187568, 47072, 137640, 140640, 321980, 74560, 82037, 87924, 179319,
        129216, 98474, 113451, 142101, 239303, 50736, 33884, 28410, 158693, 47365, 74353, 39747, 121984,
        104077, 22360, 86446, 1210219, 224745, 293943, 102244, 86673, 42182, 145372, 197201, 67941, 89375,
        138203, 36182, 275463, 20030, 45619, 28282, 149442, 442578, 121323, 48160, 161662, 14813, 12331
    },
    {
        65205, 188711, 89434, 25331, 145113, 20254, 148493, 88635, 464588, 84893, 44640, 84758, 180895,
        78460, 66590, 91959, 149851, 137734, 37019, 51764, 42096, 158027, 30685, 95637, 30183, 148511,
        74128, 24668, 48772, 645645, 208896, 147883, 54856, 44726, 25698, 115521, 118988, 41973, 45593,
        102892, 19769, 371142, 12331, 58922, 19938, 106988, 276188, 70879, 25985, 118936, 7627, 6905
    },
        {
        41626, 235007, 50608, 55227, 185567, 15856, 59706, 123079, 768235, 189194, 46989, 41982, 169615,
        78057, 84337, 46713, 106390, 177581, 17741, 109255, 54071, 109672, 29455, 51221, 28376, 65411,
        65438, 30538, 39122, 946450, 185752, 133368, 95744, 34357, 18782, 151845, 159638, 35496, 32760,
        110652, 16886, 270717, 10164, 77036, 15792, 66177, 466168, 68139, 21379, 137465, 5077, 3581
    },
        {
        33755, 154397, 44494, 10512, 84464, 15971, 45350, 71551, 387061, 25148, 33558, 28406, 94962,
        53371, 48328, 36477, 55812, 66784, 13049, 14608, 32762, 70845, 24603, 30776, 19789, 41398,
        37902, 17897, 15441, 681167, 132586, 128570, 24969, 15174, 14814, 63385, 51453, 26812, 35242,
        50257, 15665, 142574, 7872, 53152, 11427, 53199, 221896, 56347, 14608, 95130, 4392, 4366
    },
        {
        0, 0, 0, 0, 0, 0, 0, 0, 414163, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 78030, 0, 0, 0, 0, 0,
        0, 44317, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 65272, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 378723, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 83170, 0, 0, 0, 0, 0,
        0, 48289, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 57071, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 21225, 0, 0, 0, 0, 0, 81704, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 81257, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 34939, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 28353, 0, 0, 0, 0, 0, 182604, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 91359, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 30618, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 7253, 0, 0, 0, 0, 6455, 0, 0, 26537, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 21788, 0, 0, 0,
        60129, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 33877, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 30642, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 12910, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
};

#define NUM_PARTIDOS_2011 19
static const char *const NOMBRES_2011[] = {
    "PP", "PSOE", "IU", "UPyD", "CiU", "ERC", "EH Bildu", "PNV", "BNG", "CCa", "Compromís", "Foro Asturias", "PRC", "Geroa Bai", "MÉS", "Caballas", "EQUO", "PA", "PxC"
};
static const unsigned int VOTOS_2011[NUM_PARTIDOS_2011][NUM_PROVINCIAS_ESPANNA] = {
    {
        127995, 489946, 180249, 46034, 223906, 65600, 207068, 217327, 547376, 113401, 116057, 132169, 291897,
        183244, 156683, 164776, 209067, 343270, 69939, 51362, 49617, 237785, 71362, 115651, 58435, 183339,
        152672, 37401, 121422, 1719709, 357578, 471851, 126516, 115796, 58759, 240897, 284079, 95124, 128887,
        205221, 52173, 410046, 28063, 81977, 39993, 220474, 743604, 172671, 68228, 241074, 20968, 17828
    },
    {
        69981, 239318, 93495, 39698, 185526, 24278, 153692, 126512, 727220, 136853, 59878, 92822, 203251,
        88624, 87657, 95375, 170367, 182056, 41293, 78462, 65674, 185867, 36589, 106835, 40721, 165348,
        100210, 39157, 61357, 878724, 227463, 154225, 72892, 57340, 33328, 123486, 156880, 54066, 56331,
        107600, 24780, 442267, 16066, 90496, 25426, 112568, 370499, 94521, 35059, 158167, 6445, 6766
    },
    {
        14324, 57677, 16445, 6917, 83755, 4803, 24344, 21668, 237327, 24205, 11892, 13422, 54262,
        12608, 15692, 16116, 46066, 30557, 5968, 12595, 16777, 40360, 9036, 18532, 9937, 28059,
        15598, 7487, 6603, 271209, 64969, 41896, 18251, 4757, 6259, 19971, 25834, 7995, 9256,
        20152, 5237, 91519, 2385, 18561, 6103, 22373, 96417, 24223, 6161, 58904, 576, 0
    },
    {
        11614, 49662, 12225, 4662, 24721, 8217, 14174, 18525, 33111, 10886, 16090, 8739, 29761,
        12614, 12008, 13106, 17998, 8812, 4468, 5734, 1798, 26255, 9947, 9048, 5408, 13727,
        13672, 1069, 2020, 347354, 40407, 45984, 6829, 1677, 4686, 13208, 7460, 10367, 13276,
        11316, 6889, 58502, 2190, 3672, 2656, 19089, 84394, 23536, 4641, 32968, 1061, 992
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 710178, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 120156, 0, 0, 0, 0, 0,
        0, 79511, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 105846, 0, 0, 0, 0, 0, 0, 0, 0
    },
        {
        0, 0, 0, 0, 0, 0, 0, 0, 169601, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 33000, 0, 0, 0, 0, 0,
        0, 16529, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 25724, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 32439, 0, 0, 0, 0, 0, 122796, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 130055, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 49208, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 31931, 0, 0, 0, 0, 0, 208683, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 83703, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 77945, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 19811, 0, 0, 0, 0, 19054, 0, 0, 67227, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 53329, 0, 0, 0,
        90552, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 27619, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 11890, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 85797, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 92828, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 6645, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        44010, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 42415, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 31417, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1712, 0
    },
    {
        2077, 0, 2828, 3574, 4033, 725, 1801, 0, 0, 7387, 1938, 1695, 4345,
        2482, 0, 1517, 3782, 4802, 802, 4390, 0, 3852, 1273, 2001, 1471, 2149,
        2154, 0, 0, 65169, 5369, 4464, 3656, 1125, 0, 5414, 4132, 1626, 1648,
        0, 981, 11313, 559, 0, 0, 2178, 0, 2161, 0, 3858, 0, 427
    },
    {
        0, 0, 2659, 0, 0, 0, 0, 0, 0, 0, 0, 0, 19289,
        0, 0, 0, 10453, 0, 0, 0, 0, 3942, 0, 4992, 0, 4920,
        0, 0, 0, 0, 7442, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 23302, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 53142, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 2636, 0, 0, 0, 0, 0,
        0, 1074, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 3097, 0, 0, 0, 0, 0, 0, 0, 0
    },
};

#define NUM_PARTIDOS_2008 18
static const char *const NOMBRES_2008[] = {
    "PP", "PSOE", "IU", "UPyD", "CiU", "ERC", "PNV", "BNG", "CCa", "Nueva Canarias", "Nafarroa Bai", "Aralar", "EA", "CHA", "PAR", "PA", "Partido Riojano", "Unitat per les Illes"
};
static const unsigned int VOTOS_2008[NUM_PARTIDOS_2008][NUM_PROVINCIAS_ESPANNA] = {
    {
        113609, 489831, 162531, 45276, 289305, 67274, 178634, 208246, 470677, 116110, 117613, 113819, 245830,
        184853, 155549, 148363, 182307, 316688, 66282, 47858, 40722, 217874, 67668, 93984, 49748, 151340,
        143897, 32129, 110312, 1737688, 328314, 469380, 133059, 114433, 58649, 201067, 268446, 93104, 127130,
        148501, 53399, 339644, 27905, 66945, 34386, 201166, 770413, 172085, 68276, 199934, 20040, 15717
    },
    {
        109682, 384156, 136887, 69479, 326477, 40249, 223749, 209451, 1309171, 233371, 94202, 142003, 328822,
        161279, 140304, 145225, 246470, 304398, 60108, 127840, 131994, 264974, 54738, 149494, 62954, 230026,
        166350, 79500, 102693, 1401785, 359046, 251822, 117920, 94315, 51426, 215560, 249086, 82032, 94474,
        179622, 39023, 626558, 23868, 169246, 38617, 168649, 599954, 148878, 56793, 254479, 14716, 15420
    },
    {
        8104, 21087, 8755, 7120, 49936, 2987, 13197, 13447, 155674, 27471, 6735, 7409, 30958,
        8395, 6635, 8137, 34131, 11669, 3168, 15812, 10727, 26615, 4390, 13210, 3815, 19859,
        7111, 5489, 2358, 164595, 38716, 22512, 11098, 1658, 3069, 5532, 9623, 3647, 4085,
        6940, 2657, 58091, 1253, 11448, 2270, 11626, 46683, 11065, 3002, 15731, 244, 0
    },
        {
        3078, 6614, 1820, 2019, 9485, 1628, 3293, 3107, 5179, 5997, 4922, 2073, 5572,
        5094, 1790, 2546, 2797, 4468, 1011, 2620, 376, 5308, 2820, 2319, 1719, 1958,
        2532, 199, 1168, 132095, 7327, 7172, 2608, 1101, 1510, 1827, 3373, 2405, 4083,
        1750, 1631, 13467, 1106, 498, 388, 3775, 10890, 6858, 1234, 6621, 481, 367
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 547993, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 90836, 0, 0, 0, 0, 0,
        0, 60995, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 79601, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 184558, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 44030, 0, 0, 0, 0, 0,
        0, 27511, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 35433, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 31983, 0, 0, 0, 0, 0, 196242, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 77903, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 88830, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 26743, 0, 0, 0, 0, 26235, 0, 0, 70735, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 31103, 0, 0, 0,
        143526, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 38024, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 62398, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
        {
        0, 0, 0, 2917, 0, 0, 0, 0, 0, 9740, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 17332, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 5311, 0, 0, 0, 0, 0, 19605, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 25455, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3892, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 2029, 0, 0, 0, 0, 32281, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6665, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 7440, 0, 0, 0, 0, 25949, 0, 0
    },
    {
        0, 0, 1772, 0, 0, 0, 0, 0, 0, 0, 0, 0, 16058,
        0, 0, 0, 7972, 0, 0, 0, 0, 4747, 0, 4110, 0, 4637,
        0, 0, 0, 0, 11177, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 18206, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2837, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 25454, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
};

/* Voto CERA por candidatura y provincia. Las matrices de votos siguen guardando el total,
 * CERA incluido. Estas tablas son solo la parte de residentes ausentes, para restarla.
 * 2026 usa el escrutinio general publicado hasta el 8 de diciembre y se toma como final. */
static const unsigned int CERA_2023[17][NUM_PROVINCIAS_ESPANNA] = {
    {
        228, 1126, 784, 239, 3231, 264, 380, 729, 3631, 762, 690, 406, 819,
        1332, 299, 288, 541, 4246, 96, 697, 275, 1417, 199, 177, 221, 437,
        1278, 263, 1663, 19006, 1848, 963, 645, 3017, 255, 646, 4319, 602, 863,
        1548, 181, 1367, 247, 314, 89, 497, 1899, 671, 646, 1201, 31, 75
    },
    {
        337, 1313, 1049, 296, 2762, 347, 550, 815, 6415, 807, 715, 623, 789,
        1032, 561, 333, 696, 2713, 170, 1043, 739, 1461, 293, 245, 408, 539,
        1339, 564, 1047, 10411, 1780, 1213, 671, 1176, 262, 847, 2345, 460, 923,
        1057, 197, 1405, 190, 658, 178, 632, 2335, 736, 605, 1295, 33, 51
    },
    {
        110, 571, 357, 64, 1161, 83, 186, 303, 1585, 309, 280, 208, 391,
        475, 165, 119, 243, 829, 40, 207, 158, 603, 112, 82, 82, 177,
        470, 111, 316, 6253, 738, 524, 234, 669, 87, 321, 865, 180, 257,
        0, 64, 558, 83, 142, 32, 217, 944, 251, 204, 507, 10, 14
    },
    {
        142, 814, 328, 171, 1020, 79, 202, 389, 3488, 403, 258, 180, 588,
        446, 343, 158, 516, 1233, 43, 638, 254, 730, 107, 139, 150, 253,
        430, 148, 235, 7199, 920, 544, 331, 382, 85, 347, 1019, 161, 255,
        302, 83, 1063, 32, 231, 45, 256, 1904, 356, 109, 704, 9, 6
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 2301, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 302, 0, 0, 0, 0, 0,
        0, 264, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 263, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 2038, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 336, 0, 0, 0, 0, 0,
        0, 246, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 200, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 154, 0, 0, 0, 0, 0, 449, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 943, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 262, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 118, 0, 0, 0, 0, 0, 677, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 635, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 662, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 174, 0, 0, 0, 0, 208, 0, 0, 603, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 242, 0, 0, 0,
        1414, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0,
        30, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 410, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 102, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 655, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 88, 0, 0, 0, 0, 0,
        0, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 19, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 56, 0, 0, 0, 0, 67, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        176, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 15, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 19
    }
};
static const unsigned int CERA_2019_11[20][NUM_PROVINCIAS_ESPANNA] = {
    {
        259, 946, 764, 156, 2144, 207, 332, 352, 3223, 613, 456, 436, 593,
        598, 370, 217, 549, 1877, 119, 677, 336, 1006, 177, 180, 342, 267,
        944, 271, 645, 8425, 1223, 726, 491, 878, 179, 393, 1467, 292, 771,
        356, 143, 1005, 118, 423, 157, 333, 1567, 540, 341, 906, 50, 45
    },
    {
        115, 466, 321, 118, 1232, 142, 154, 249, 1062, 407, 297, 170, 300,
        425, 124, 121, 205, 1798, 52, 246, 115, 501, 68, 66, 102, 161,
        594, 114, 588, 7141, 614, 424, 0, 1042, 144, 139, 1666, 242, 481,
        278, 65, 578, 75, 158, 51, 164, 717, 314, 261, 488, 32, 31
    },
    {
        69, 393, 222, 22, 798, 54, 123, 181, 785, 175, 178, 154, 325,
        291, 108, 89, 209, 532, 32, 132, 71, 423, 83, 74, 77, 136,
        295, 54, 177, 5316, 551, 385, 148, 329, 48, 159, 509, 136, 203,
        142, 44, 558, 43, 92, 18, 177, 733, 243, 92, 375, 18, 21
    },
    {
        127, 635, 290, 150, 908, 82, 191, 254, 2337, 483, 215, 204, 540,
        301, 215, 154, 411, 779, 55, 576, 175, 539, 99, 127, 162, 234,
        363, 154, 207, 4492, 691, 406, 307, 231, 96, 266, 699, 154, 291,
        193, 67, 850, 39, 180, 49, 189, 1032, 375, 104, 477, 13, 17
    },
    {
        55, 326, 186, 20, 522, 38, 113, 104, 1262, 97, 162, 103, 231,
        150, 72, 81, 180, 426, 27, 99, 105, 337, 53, 58, 92, 105,
        243, 76, 103, 3849, 401, 233, 0, 197, 52, 112, 364, 89, 210,
        125, 39, 369, 43, 175, 22, 111, 500, 204, 81, 356, 9, 10
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 3555, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 542, 0, 0, 0, 0, 0,
        0, 521, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 455, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 2437, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 418, 0, 0, 0, 0, 0,
        0, 302, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 272, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 1533, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 220, 0, 0, 0, 0, 0,
        0, 113, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 173, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 84, 0, 0, 0, 0, 0, 282, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 560, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 160, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 133, 0, 0, 0, 0, 0, 731, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 636, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 370, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 87, 0, 0, 0, 0, 113, 0, 0, 289, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 69, 0, 0, 0,
        242, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        250, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 628, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 235, 0, 0, 215, 0, 0, 47, 278, 87, 0, 0, 103,
        0, 129, 0, 0, 221, 0, 0, 0, 133, 0, 0, 0, 0,
        0, 0, 0, 2396, 131, 130, 0, 0, 0, 48, 131, 0, 0,
        40, 0, 237, 0, 0, 0, 0, 907, 0, 0, 207, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 86, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 87, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 60, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 28
    }
};
static const unsigned int CERA_2019_04[21][NUM_PROVINCIAS_ESPANNA] = {
    {
        237, 808, 559, 123, 1669, 185, 288, 299, 2732, 506, 332, 337, 478,
        524, 304, 196, 432, 1054, 74, 595, 259, 830, 124, 138, 281, 252,
        702, 222, 463, 6823, 943, 561, 377, 641, 151, 278, 1121, 247, 567,
        265, 109, 844, 50, 306, 129, 294, 1271, 436, 271, 751, 34, 3
    },
    {
        77, 316, 240, 78, 839, 97, 98, 179, 557, 255, 200, 126, 221,
        367, 84, 55, 158, 994, 26, 184, 58, 318, 43, 38, 68, 110,
        392, 50, 474, 4308, 441, 274, 0, 893, 103, 116, 1380, 200, 323,
        188, 48, 347, 54, 92, 45, 133, 491, 215, 237, 323, 24, 2
    },
    {
        56, 238, 143, 21, 564, 37, 92, 128, 536, 107, 115, 90, 238,
        206, 68, 57, 149, 243, 21, 97, 47, 265, 47, 42, 49, 78,
        207, 34, 64, 3723, 357, 245, 133, 245, 37, 117, 329, 98, 144,
        113, 39, 400, 18, 70, 18, 120, 514, 171, 77, 247, 13, 3
    },
    {
        124, 524, 260, 123, 796, 64, 158, 209, 1991, 338, 204, 164, 531,
        266, 190, 122, 369, 520, 43, 504, 149, 525, 71, 118, 149, 198,
        309, 120, 155, 4344, 663, 368, 234, 202, 82, 239, 582, 117, 219,
        202, 53, 800, 22, 167, 29, 162, 890, 312, 72, 462, 16, 1
    },
    {
        118, 460, 221, 43, 824, 74, 158, 138, 1728, 191, 217, 157, 360,
        284, 120, 109, 232, 409, 30, 169, 180, 457, 78, 69, 119, 155,
        332, 128, 158, 5938, 559, 310, 0, 256, 92, 183, 491, 118, 245,
        196, 62, 538, 27, 228, 36, 174, 749, 314, 103, 527, 16, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 3422, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 484, 0, 0, 0, 0, 0,
        0, 472, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 422, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 1816, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 360, 0, 0, 0, 0, 0,
        0, 282, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 222, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 583, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 75, 0, 0, 0, 0, 0,
        0, 38, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 59, 0, 0, 0, 0, 0, 159, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 462, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 119, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 97, 0, 0, 0, 0, 0, 592, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 514, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 197, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 59, 0, 0, 0, 0, 96, 0, 0, 268, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 78, 0, 0, 0,
        371, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 32, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 146, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 96, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 673, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        110, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 507, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 74, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 97, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 15, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        8, 81, 41, 6, 116, 10, 14, 40, 216, 37, 22, 15, 48,
        27, 14, 14, 20, 183, 6, 26, 27, 66, 10, 13, 15, 9,
        45, 23, 73, 445, 75, 49, 33, 93, 10, 17, 134, 17, 43,
        22, 4, 63, 5, 24, 4, 25, 99, 24, 27, 29, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    }
};
static const unsigned int CERA_2016[13][NUM_PROVINCIAS_ESPANNA] = {
    {
        153, 628, 424, 130, 1747, 181, 219, 184, 1504, 428, 405, 269, 490,
        634, 173, 148, 329, 2443, 53, 371, 175, 648, 105, 115, 161, 211,
        859, 147, 818, 8861, 755, 672, 543, 1531, 169, 268, 2190, 337, 541,
        382, 77, 744, 119, 180, 76, 261, 1023, 446, 445, 624, 35, 44
    },
    {
        156, 428, 471, 51, 1374, 134, 223, 82, 1395, 288, 208, 287, 297,
        328, 150, 128, 293, 1014, 37, 308, 155, 616, 83, 108, 163, 162,
        574, 117, 395, 3454, 648, 469, 221, 550, 71, 165, 800, 128, 353,
        154, 59, 497, 73, 171, 86, 196, 716, 213, 232, 386, 27, 22
    },
    {
        208, 1098, 543, 240, 1486, 132, 271, 270, 3569, 741, 345, 288, 779,
        550, 421, 218, 512, 1457, 86, 1043, 266, 878, 150, 182, 251, 342,
        658, 208, 381, 7418, 1014, 670, 417, 431, 131, 444, 1127, 231, 429,
        329, 100, 1207, 80, 307, 111, 276, 2357, 504, 187, 798, 23, 29
    },
    {
        93, 454, 230, 38, 721, 77, 128, 88, 1675, 184, 198, 143, 325,
        246, 127, 114, 196, 484, 34, 183, 124, 396, 79, 89, 103, 128,
        289, 84, 123, 5886, 493, 387, 162, 182, 65, 183, 397, 113, 229,
        192, 71, 545, 50, 184, 41, 144, 720, 311, 89, 521, 7, 9
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 2199, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 332, 0, 0, 0, 0, 0,
        0, 222, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 212, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 1323, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 206, 0, 0, 0, 0, 0,
        0, 190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 106, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 35, 0, 0, 0, 0, 0, 152, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 388, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 64, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 60, 0, 0, 0, 0, 0, 422, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 345, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 144, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 43, 0, 0, 0, 0, 52, 0, 0, 111, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 26, 0, 0, 0,
        147, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        12, 32, 45, 8, 104, 6, 11, 19, 190, 14, 23, 22, 41,
        35, 10, 13, 12, 132, 3, 27, 20, 61, 8, 12, 9, 12,
        40, 10, 55, 255, 60, 51, 18, 99, 14, 18, 133, 18, 24,
        23, 2, 36, 11, 16, 3, 14, 71, 20, 30, 21, 6, 1
    },
    {
        0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    }
};
/* Diciembre de 2015 no publica el CERA de cada candidatura: solo el total provincial
 * de votos a candidaturas, 87978, y dos listas menores que no están guardadas. */

static const unsigned int CERA_2011[19][NUM_PROVINCIAS_ESPANNA] = {
    {
        112, 448, 368, 86, 1442, 138, 174, 250, 687, 364, 447, 206, 222,
        491, 138, 91, 178, 2707, 55, 284, 125, 550, 80, 65, 187, 144,
        779, 101, 1186, 5941, 479, 497, 398, 1664, 179, 237, 2216, 416, 457,
        216, 75, 499, 5, 140, 70, 163, 587, 344, 356, 510, 24, 37
    },
    {
        219, 492, 759, 93, 2327, 205, 234, 207, 1257, 462, 309, 419, 263,
        519, 196, 139, 334, 2391, 67, 394, 200, 972, 94, 108, 298, 242,
        1050, 180, 1179, 3622, 789, 553, 258, 1033, 126, 328, 1480, 208, 557,
        268, 70, 560, 8, 290, 191, 188, 736, 272, 359, 551, 27, 21
    },
    {
        49, 96, 122, 21, 442, 19, 31, 36, 818, 82, 61, 41, 0,
        61, 51, 26, 0, 175, 22, 87, 0, 0, 28, 0, 108, 0,
        107, 68, 103, 966, 0, 121, 37, 76, 14, 28, 145, 30, 57,
        29, 18, 0, 0, 0, 40, 54, 178, 63, 38, 0, 0, 0
    },
    {
        14, 96, 45, 15, 143, 13, 25, 39, 92, 60, 49, 23, 36,
        53, 28, 16, 25, 59, 4, 48, 8, 75, 14, 22, 21, 31,
        78, 5, 38, 1165, 92, 75, 30, 32, 12, 30, 57, 30, 66,
        26, 11, 87, 0, 17, 6, 18, 117, 54, 23, 119, 2, 6
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 1884, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 330, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 250, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 353, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 75, 0, 0, 0, 0, 0,
        0, 63, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 63, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 50, 0, 0, 0, 0, 0, 212, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 400, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 74, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 54, 0, 0, 0, 0, 0, 416, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 256, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 321, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 107, 0, 0, 0, 0, 133, 0, 0, 231, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 137, 0, 0, 0,
        153, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 51, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 33, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 140, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 269, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        107, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 50, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 47, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        16, 0, 24, 26, 82, 10, 18, 0, 0, 70, 30, 14, 18,
        54, 0, 2, 28, 54, 4, 96, 0, 52, 6, 14, 32, 18,
        40, 0, 0, 616, 38, 36, 22, 0, 0, 32, 48, 20, 34,
        0, 6, 76, 0, 0, 0, 6, 0, 46, 0, 56, 0, 0
    },
    {
        0, 0, 42, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8,
        0, 0, 0, 4, 0, 0, 0, 0, 35, 0, 4, 0, 15,
        0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 30, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0,
        0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    }
};
static const unsigned int CERA_2008[18][NUM_PROVINCIAS_ESPANNA] = {
    {
        292, 1498, 1165, 195, 6820, 527, 448, 968, 3929, 1312, 1372, 731, 986,
        2251, 376, 330, 677, 13326, 154, 865, 343, 1707, 216, 236, 360, 459,
        2898, 379, 4693, 14969, 1593, 1712, 1441, 9235, 618, 856, 11235, 1298, 1988,
        1905, 244, 1218, 475, 374, 252, 504, 2797, 897, 1574, 1224, 138, 207
    },
    {
        1099, 3417, 5756, 300, 16158, 1355, 1480, 1807, 11884, 2624, 1797, 2516, 2689,
        3270, 846, 745, 2511, 25012, 397, 2181, 1105, 6928, 442, 784, 1045, 1707,
        7251, 1479, 10332, 21036, 5683, 3327, 2083, 11942, 896, 2504, 19174, 1364, 4453,
        5543, 349, 3319, 753, 1287, 791, 1226, 5392, 1417, 3068, 2598, 287, 314
    },
    {
        33, 116, 93, 11, 642, 30, 57, 71, 775, 97, 64, 59, 120,
        84, 36, 36, 219, 295, 28, 156, 67, 225, 20, 41, 49, 76,
        130, 103, 106, 1098, 224, 115, 63, 139, 22, 46, 192, 35, 66,
        53, 24, 178, 7, 96, 25, 66, 245, 77, 39, 121, 4, 0
    },
    {
        12, 46, 32, 11, 86, 12, 33, 14, 100, 79, 30, 20, 33,
        34, 7, 11, 17, 118, 6, 64, 10, 87, 8, 6, 14, 11,
        36, 8, 56, 805, 58, 42, 31, 76, 8, 21, 64, 15, 47,
        50, 9, 63, 6, 6, 2, 14, 68, 35, 25, 51, 4, 3
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 7400, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 864, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 654, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 340, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 139, 0, 0, 0, 0, 0, 1713, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 1012, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 1223, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 361, 0, 0, 0, 0, 738, 0, 0, 787, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 1347, 0, 0, 0,
        9024, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 56, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 325, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 7, 0, 0, 0, 0, 0, 53, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 139, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 19, 0, 0, 0, 0, 0, 109, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 196, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 29, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 12, 0, 0, 0, 0, 126, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 29, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 27, 0, 0, 0, 0, 105, 0, 0
    },
    {
        0, 0, 43, 0, 0, 0, 0, 0, 0, 0, 0, 0, 50,
        0, 0, 0, 30, 0, 0, 0, 0, 70, 0, 7, 0, 23,
        0, 0, 0, 0, 52, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 60, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 139, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    }
};

static const int COMUNIDAD_POR_PROVINCIA[NUM_PROVINCIAS_ESPANNA] = {
    8,3,0,7,13,5,12,11,1,7,5,12,0,15,3,8,0,4,8,7,1,0,8,0,10,0,
    5,1,4,2,0,9,14,4,5,6,4,16,5,6,5,0,5,1,10,8,3,5,5,10,17,18
};

static pais crearPaisDesdeDatosElectorales(const char *nombre, const char **nombres,
                                           const int *escannos, int n) {
    circunscripcion *circunscripciones = calloc(n, sizeof(circunscripcion));
    pais p = {NULL, NULL, 0};
    if (!circunscripciones) return p;
    for (int i = 0; i < n; i++) {
        circunscripciones[i].nombre = (string)nombres[i];
        circunscripciones[i].numEscannos = escannos[i];
    }
    p = crearPais((string)nombre, circunscripciones, n);
    free(circunscripciones);
    return p;
}

static pais crearEspannaAutonomica(int tipoReparto) {
    static const char *nombres[] = {
        "Andalucía", "Cataluña", "Madrid", "Comunidad Valenciana", "Galicia",
        "Castilla y León", "Canarias", "País Vasco", "Castilla-La Mancha", "Murcia",
        "Aragón", "Baleares", "Extremadura", "Asturias", "Navarra", "Cantabria",
        "La Rioja", "Ceuta", "Melilla"
    };
    static const int actuales[] = {61,48,37,33,23,31,15,18,21,10,13,8,9,7,5,5,4,1,1};
    static const int poblacionalCon3Fijos[] = {47,44,39,31,17,15,14,14,14,11,10,9,8,8,6,6,5,1,1};
    static const int poblacional[] = {50,47,41,33,18,16,15,15,14,10,9,8,7,6,4,3,2,1,1};
    static const int poblacionalReducida[] = {44,42,38,30,16,15,14,14,13,10,9,8,7,7,6,5,4,1,1};
    const int *escannos = actuales;
    if (tipoReparto == 1) escannos = poblacionalCon3Fijos;
    else if (tipoReparto == 2) escannos = poblacional;
    else if (tipoReparto == 3) escannos = poblacionalReducida;
    return crearPaisDesdeDatosElectorales("España", nombres, escannos, 19);
}

static pais crearEspannaProvincial(void) {
    static const char *nombres[] = {
        "Albacete","Alicante","Almería","Álava","Asturias","Ávila","Badajoz","Baleares",
        "Barcelona","Bizkaia","Burgos","Cáceres","Cádiz","Cantabria","Castellón","Ciudad Real",
        "Córdoba","A Coruña","Cuenca","Gipuzkoa","Girona","Granada","Guadalajara","Huelva",
        "Huesca","Jaén","León","Lleida","Lugo","Madrid","Málaga","Murcia","Navarra","Ourense",
        "Palencia","Las Palmas","Pontevedra","La Rioja","Salamanca","Santa Cruz de Tenerife",
        "Segovia","Sevilla","Soria","Tarragona","Teruel","Toledo","Valencia","Valladolid",
        "Zamora","Zaragoza","Ceuta","Melilla"
    };
    static const int escannos[] = {
        4,12,6,4,7,3,5,8,32,8,4,4,9,5,5,5,6,8,3,6,6,7,3,5,3,5,4,4,4,37,11,
        10,5,4,3,8,7,4,4,7,3,12,2,6,3,6,16,5,3,7,1,1
    };
    return crearPaisDesdeDatosElectorales("España", nombres, escannos, 52);
}

sistemaElectoral crearPaisEspanna(void) {
    const char *opciones[] = {
        "autonomicas-actuales", "autonomicas-poblacionales-con-3-fijos",
        "autonomicas-poblacionales", "autonomicas-poblacionales-reducidas", "provinciales", "unica"
    };
    string opcion = elegirOpcion("Circunscripciones de España", opciones, 6);
    pais p;
    if (strcasecmp(opcion, "autonomicas-actuales") == 0) p = crearEspannaAutonomica(0);
    else if (strcasecmp(opcion, "autonomicas-poblacionales-con-3-fijos") == 0) p = crearEspannaAutonomica(1);
    else if (strcasecmp(opcion, "autonomicas-poblacionales") == 0) p = crearEspannaAutonomica(2);
    else if (strcasecmp(opcion, "autonomicas-poblacionales-reducidas") == 0) p = crearEspannaAutonomica(3);
    else if (strcasecmp(opcion, "provinciales") == 0) p = crearEspannaProvincial();
    else {
        const char *nombre[] = {"España"};
        const int escannos[] = {350};
        p = crearPaisDesdeDatosElectorales("España", nombre, escannos, 1);
    }
    int total = 0;
    for (int i = 0; i < p.numCircunscripciones; i++) total += p.circunscripciones[i].numEscannos;
    if (strcasecmp(opcion, "autonomicas-poblacionales-reducidas") == 0) total = 299;
    sistemaCalculoEscannos calculo = preguntarCalculoElectoral();
    double umbralCirc = leerPorcentajeElectoral("Umbral porcentual de la circunscripción: ");
    double umbralNac = leerPorcentajeElectoral("Umbral porcentual nacional: ");
    sistemaElectoral sistema = crearSistemaElectoral(p, total, umbralCirc, umbralNac, calculo);
    liberarSistemaCalculoEscannos(&calculo);
    liberarPais(&p);
    return sistema;
}

sistemaElectoral creaPaisEspanna(void) {
    return crearPaisEspanna();
}

static boolean obtenerDatosEleccionEspanna(
    const char *eleccion, const char *const **nombres, int *numPartidos,
    const unsigned int (**votos)[NUM_PROVINCIAS_ESPANNA]) {
    if (!eleccion || !nombres || !numPartidos || !votos) return FALSE;
    *nombres = NULL;
    *numPartidos = 0;
    *votos = NULL;
    if (strcasecmp(eleccion, "2026") == 0) {
        *nombres = NOMBRES_2026;
        *numPartidos = NUM_PARTIDOS_2026;
        *votos = VOTOS_2026;
    } else if (strcasecmp(eleccion, "2023") == 0) {
        *nombres = NOMBRES_2023; *numPartidos = NUM_PARTIDOS_2023; *votos = VOTOS_2023;
    } else if (strcasecmp(eleccion, "noviembre-2019") == 0 || strcasecmp(eleccion, "2019-11") == 0) {
        *nombres = NOMBRES_2019_11; *numPartidos = NUM_PARTIDOS_2019_11; *votos = VOTOS_2019_11;
    } else if (strcasecmp(eleccion, "abril-2019") == 0 || strcasecmp(eleccion, "2019-04") == 0) {
        *nombres = NOMBRES_2019_04; *numPartidos = NUM_PARTIDOS_2019_04; *votos = VOTOS_2019_04;
    } else if (strcasecmp(eleccion, "2016") == 0) {
        *nombres = NOMBRES_2016; *numPartidos = NUM_PARTIDOS_2016; *votos = VOTOS_2016;
    } else if (strcasecmp(eleccion, "2015") == 0) {
        *nombres = NOMBRES_2015; *numPartidos = NUM_PARTIDOS_2015; *votos = VOTOS_2015;
    } else if (strcasecmp(eleccion, "2011") == 0) {
        *nombres = NOMBRES_2011; *numPartidos = NUM_PARTIDOS_2011; *votos = VOTOS_2011;
    } else if (strcasecmp(eleccion, "2008") == 0) {
        *nombres = NOMBRES_2008; *numPartidos = NUM_PARTIDOS_2008; *votos = VOTOS_2008;
    } else return FALSE;
    return TRUE;
}

partidosPoliticos crearPartidosEleccionEspanna(string eleccion) {
    const char *const *nombres;
    const unsigned int (*votos)[NUM_PROVINCIAS_ESPANNA];
    int numPartidos;
    partidosPoliticos vacio = {NULL, 0};
    if (obtenerDatosEleccionEspanna(eleccion, &nombres, &numPartidos, &votos) != TRUE)
        return vacio;
    (void)votos;
    return crearPartidosPoliticos((const string *)nombres, numPartidos);
}

partidosPoliticos crearPartidosPilotoEspanna(void) {
    return crearPartidosEleccionEspanna("2026");
}

static int indiceProvinciaElectoral(const char *nombre) {
    static const char *provincias[NUM_PROVINCIAS_ESPANNA] = {
        "Albacete","Alicante","Almería","Álava","Asturias","Ávila","Badajoz","Baleares",
        "Barcelona","Bizkaia","Burgos","Cáceres","Cádiz","Cantabria","Castellón","Ciudad Real",
        "Córdoba","A Coruña","Cuenca","Gipuzkoa","Girona","Granada","Guadalajara","Huelva",
        "Huesca","Jaén","León","Lleida","Lugo","Madrid","Málaga","Murcia","Navarra","Ourense",
        "Palencia","Las Palmas","Pontevedra","La Rioja","Salamanca","Santa Cruz de Tenerife",
        "Segovia","Sevilla","Soria","Tarragona","Teruel","Toledo","Valencia","Valladolid",
        "Zamora","Zaragoza","Ceuta","Melilla"
    };
    if (!nombre) return -1;
    for (int i = 0; i < NUM_PROVINCIAS_ESPANNA; i++)
        if (strcmp(nombre, provincias[i]) == 0) return i;
    if (strcmp(nombre, "Araba/Álava") == 0) return 3;
    if (strcmp(nombre, "Alicante/Alacant") == 0) return 1;
    if (strcmp(nombre, "Balears, Illes") == 0 || strcmp(nombre, "Illes Balears") == 0) return 7;
    if (strcmp(nombre, "Valencia/València") == 0) return 46;
    return -1;
}

static int indiceComunidadElectoral(const char *nombre) {
    static const char *comunidades[] = {
        "Andalucía","Cataluña","Madrid","Comunidad Valenciana","Galicia","Castilla y León",
        "Canarias","País Vasco","Castilla-La Mancha","Murcia","Aragón","Baleares",
        "Extremadura","Asturias","Navarra","Cantabria","La Rioja","Ceuta","Melilla"
    };
    if (!nombre) return -1;
    for (int i = 0; i < 19; i++) if (strcmp(nombre, comunidades[i]) == 0) return i;
    if (strcmp(nombre, "CyL") == 0) return 5;
    if (strcmp(nombre, "Castilla La-Mancha") == 0 || strcmp(nombre, "La Mancha") == 0) return 8;
    if (strcmp(nombre, "Com. Valenciana") == 0) return 3;
    return -1;
}

static boolean provinciaPerteneceCircunscripcion(const char *nombre, int provincia) {
    int indiceProvincia = indiceProvinciaElectoral(nombre);
    if (indiceProvincia >= 0) return indiceProvincia == provincia ? TRUE : FALSE;
    if (strcmp(nombre, "España") == 0) return TRUE;
    int comunidad = indiceComunidadElectoral(nombre);
    return comunidad >= 0 && COMUNIDAD_POR_PROVINCIA[provincia] == comunidad ? TRUE : FALSE;
}

matrizVotos crearVotosEleccionEspanna(const pais *p, string eleccion) {
    const char *const *nombres;
    const unsigned int (*votos)[NUM_PROVINCIAS_ESPANNA];
    int numPartidos;
    matrizVotos resultado = {NULL, 0, 0, FALSE};
    if (!p || p->numCircunscripciones <= 0 ||
        obtenerDatosEleccionEspanna(eleccion, &nombres, &numPartidos, &votos) != TRUE)
        return resultado;
    (void)nombres;
    resultado = crearMatrizVotos(numPartidos, p->numCircunscripciones, FALSE);
    if (!resultado.votos) return resultado;

    for (int c = 0; c < p->numCircunscripciones; c++) {
        const char *nombreCirc = p->circunscripciones[c].nombre;
        for (int partido = 0; partido < numPartidos; partido++)
            for (int provincia = 0; provincia < NUM_PROVINCIAS_ESPANNA; provincia++)
                if (provinciaPerteneceCircunscripcion(nombreCirc, provincia) == TRUE)
                    resultado.votos[partido][c] += votos[partido][provincia];
    }
    return resultado;
}

matrizVotos crearVotosCeraProvincialEspanna(string eleccion) {
    const unsigned int (*cera)[NUM_PROVINCIAS_ESPANNA] = NULL;
    int numPartidos = 0;
    matrizVotos resultado = {NULL, 0, 0, FALSE};
    if (!eleccion) return resultado;
    if (strcasecmp(eleccion, "2023") == 0) {
        cera = CERA_2023; numPartidos = NUM_PARTIDOS_2023;
    } else if (strcasecmp(eleccion, "noviembre-2019") == 0 || strcasecmp(eleccion, "2019-11") == 0) {
        cera = CERA_2019_11; numPartidos = NUM_PARTIDOS_2019_11;
    } else if (strcasecmp(eleccion, "abril-2019") == 0 || strcasecmp(eleccion, "2019-04") == 0) {
        cera = CERA_2019_04; numPartidos = NUM_PARTIDOS_2019_04;
    } else if (strcasecmp(eleccion, "2016") == 0) {
        cera = CERA_2016; numPartidos = NUM_PARTIDOS_2016;
    } else if (strcasecmp(eleccion, "2011") == 0) {
        cera = CERA_2011; numPartidos = NUM_PARTIDOS_2011;
    } else if (strcasecmp(eleccion, "2008") == 0) {
        cera = CERA_2008; numPartidos = NUM_PARTIDOS_2008;
    } else if (strcasecmp(eleccion, "2026") == 0) {
        cera = CERA_2026; numPartidos = NUM_PARTIDOS_2026;
    } else return resultado;

    resultado = crearMatrizVotos(numPartidos, NUM_PROVINCIAS_ESPANNA, FALSE);
    if (!resultado.votos) return resultado;
    for (int partido = 0; partido < numPartidos; partido++)
        for (int provincia = 0; provincia < NUM_PROVINCIAS_ESPANNA; provincia++)
            resultado.votos[partido][provincia] = cera[partido][provincia];
    return resultado;
}

matrizVotos crearVotosPilotoEspanna(const pais *p) {
    return crearVotosEleccionEspanna(p, "2026");
}
