# Justificación de órdenes — Obligatorio 2

> **Instrucciones** (borrar esta sección antes de entregar): para cada ejercicio cuya
> letra plantea restricciones de órdenes (tiempo o espacio), justificar brevemente por
> qué la solución cumple, indicando qué estructuras de datos o algoritmos se utilizaron.
> Ejemplo: "La letra exige inserción en O(log n); usamos un min-heap sobre arreglo,
> donde flotar/hundir recorren a lo sumo la altura del árbol". Si un ejercicio no tiene
> restricciones de órdenes, indicarlo.

## Ejercicio 6
- Restricciones de órdenes: Orden espacial: O(n) y orden temporal O(n) / Justificación: El orden espacial se cumple, ya que, al momento de crear el array inicial, lo creamos con una cantidad constante de elementos, lo que hace que el array tenga un orden espacial O(1), porque no depende del tamaño de n. El resto de los elementos que creamos son variables que tienen orden O(1). Por lo tanto, nuestro orden espacial es O(1), lo que cumple con la restricción O(n) planteada por la letra.

El orden temporal se cumple, ya que lo que nosotros hacemos es primero leer los n elementos para sumarle uno a la posición correspondiente del array de frecuencias, lo que tiene un orden O(n). Luego recorremos el array desde el final hasta el inicio, lo que, por sí solo, tiene un orden O(1) al ser de largo constante. Dentro de este recorrido tenemos un while que, en el peor caso, suponiendo que todas las frecuencias sean pares, se ejecuta n/2 veces en total, lo que tiene un orden O(n/2). Como tenemos que hacer lo mismo al revés, obtenemos nuevamente un orden O(n/2). Luego de sumar y simplificar los órdenes, nos queda O(n). La estrategia utilizada es greedy, ya que colocamos los pares de números mayores hacia los extremos y elegimos el mayor número con frecuencia impar para el centro.

## Ejercicio 7
- Restricciones de órdenes Orden espacial: O(n) y orden temporal O(n log n) / Justificación: 
El orden espacial se cumple, ya que las variables que creamos son de orden espacial O(1) y, además, creamos dos arrays de largo n, lo que hace que tengamos O(2n). Por otra parte, la función recursiva tiene una profundidad de O(log n) y en cada llamada solamente se crean variables de orden O(1), ya que reutilizamos los mismos arrays. Luego de sumar los órdenes, nos queda O(2n + log n), pero como las constantes y los términos de menor crecimiento no se toman en cuenta, nos queda O(n).

Para el orden temporal, nosotros utilizamos la técnica de dividir y conquistar, mediante una modificación del algoritmo Merge Sort. En la función auxiliar, lo que hacemos es dividir el arreglo en dos partes más chicas, lo que nos deja una profundidad de O(log n).
Luego, dentro de cada instancia de la función recursiva, verificamos las remontadas cruzadas. Para esto, primero se ejecuta el for, que recorre la mitad izquierda del subarreglo, y luego se ejecuta el while. Como la variable j se inicializa afuera del for y nunca retrocede, el while recorre como máximo una vez la mitad derecha del subarreglo durante toda la ejecución del for. Por lo tanto, los órdenes no se multiplican y, considerando todas las llamadas de un mismo nivel de la recursión, nos queda un orden O(n).
En la siguiente parte se juntan los arrays en el array auxiliar. Aunque sean tres whiles, entre los tres recorremos todos los elementos del subarreglo una sola vez. Por lo tanto, considerando todas las llamadas de un mismo nivel, nos queda O(n). Por último, en la última parte de la función auxiliar, se copian los elementos del array auxiliar hacia el array original, lo que también tiene un orden O(n) por nivel.
Como en cada nivel de la recursión tenemos un orden O(n) y la función tiene una profundidad de O(log n), el orden temporal final es O(n log n).

## Ejercicio 8
- Restricciones de órdenes Orden espacial: O(N ⋅ W ⋅ L0 ⋅ L1 ⋅ L2 ⋅ L3 ). y orden temporal O(N ⋅ W ⋅ L0 ⋅ L1 ⋅ L2 ⋅ L3 ) / Justificación: 
Nosotros creemos que se cumple el orden temporal porque lo que nosotros hacemos dentro de este ejercicio es crear 3 arreglos de largo N lo que nos queda en O(n) y despues creamos una "matriz" de seis dimensiones la cual nos quedo de tamaño N ⋅ W ⋅ L0 ⋅ L1 ⋅ L2 ⋅ L3 lo que nos da O(N ⋅ W ⋅ L0 ⋅ L1 ⋅ L2 ⋅ L3 ) en conclusion al ser la tabla mucho mas grande que los otros arreglos estos no se toman en cuenta lo que hace que nos quede orden espacial O(N ⋅ W ⋅ L0 ⋅ L1 ⋅ L2 ⋅ L3 ).

Para calcular el orden temporal, lo primero que nosotros hacemos dentro de este ejercicio es cargar los N datos dentro de los arrays, lo que nos queda en O(N). Luego inicializamos todos los elementos de nuestra matriz, lo que tiene el mismo orden que la cantidad de posiciones que contiene.
La siguiente parte es en la que realizamos todas las operaciones. Por cada iteración tenemos que revisar si se cumple alguna de las condiciones que declaramos, para determinar si conviene comprar o no el producto correspondiente. Realizar las operaciones dentro de cada iteración tiene un orden O(1) y, como tenemos seis for anidados que recorren todas las combinaciones posibles de las dimensiones, nos queda O(N · W · L0 · L1 · L2 · L3), siguiendo la notación de la letra.
Por último, liberamos la memoria utilizada, lo que no supera el orden de creación y resolución de la matriz. En conclusión, luego de sumar y simplificar todos los órdenes, nos queda un orden temporal O(N · W · L0 · L1 · L2 · L3), con la aclaración realizada anteriormente sobre los límites iguales a cero.

## Ejercicio 9
- Restricciones de órdenes Orden espacial: O(K^2) y orden temporal O(K^2) / Justificación: 
El orden espacial se cumple, ya que lo que nosotros hicimos fue crear dos arreglos de largo K, lo que nos queda en O(2K), que es lo mismo que O(K). Luego creamos una matriz de tres dimensiones para aplicar programación dinámica con memoización, las cuales tienen un tamaño de (K) · (K) · 2. Como el 2 es una constante, no se toma en cuenta y nos queda un orden O(K²).
Por último, dentro de las llamadas recursivas de la función solo se crean variables de orden O(1) y, como la profundidad máxima de la recursión es K + 1, nos queda un orden espacial O(K). Luego de realizar la suma de los órdenes, nos queda O(K² + 3K), pero como no tomamos en cuenta los términos de menor crecimiento, nos queda O(K²).

Para la parte del orden temporal, lo primero que hicimos fue inicializar los arreglos y luego rellenarlos, lo que nos queda en O(3K), que es lo mismo que O(K). Luego inicializamos la matriz, que es de tamaño (K) · (K) · 2, lo que, luego de simplificar, nos queda en O(K²).
En la parte de la función recursiva, primero tenemos el caso base, que tiene un orden O(1), y luego la verificación de si el estado ya fue calculado, que también tiene un orden O(1). Después tenemos la parte que se encarga de evaluar si conviene bailar o no bailar.
Como tenemos dos posibles valores para la variable anterior, K rondas y K + 1 posibles valores para la diferencia de goles, la cantidad máxima de estados que podemos calcular está acotada por K · (K + 1) · 2, lo que, luego de simplificar, nos queda en O(K²).
Gracias a la memoización, cada estado se calcula completamente una sola vez, ya que, si volvemos a llegar a un estado que ya fue calculado, obtenemos directamente el resultado almacenado en la matriz. Además, dentro de cada estado realizamos operaciones de orden constante y como máximo dos llamadas recursivas.
En conclusión, luego de sumar y simplificar los órdenes, nos queda un orden temporal O(K²).

## Ejercicio 10
- Sin restricciones de órdenes. / Justificación: 
Para este ejercicio utilizamos la técnica de backtracking con podas. Si bien la letra no establece restricciones de órdenes, sí exige que se realicen las podas posibles. Por esta razón, lo que nosotros hacemos es verificar las condiciones a medida que vamos asignando los dígitos a las letras y comprobando la suma columna por columna. De esta manera, evitamos continuar explorando aquellas soluciones que no pueden llegar a ser válidas, reduciendo la cantidad de combinaciones que tenemos que evaluar.

