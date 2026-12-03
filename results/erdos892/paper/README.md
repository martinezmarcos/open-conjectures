# Potencias de primos y umbrales en conjuntos cuasi-primitivos

Borrador de investigación · 3 de diciembre de 2026.

Para un conjunto $`B`$ de enteros mayores que uno escribimos $`f(B)=\sum_{n\in B}1/(n\log n)`$. Llamamos cuasi-primitivo a $`B`$ si el máximo común divisor de dos elementos incomparables por divisibilidad nunca pertenece a $`B`$. Erdős y Zhang conjeturaron que $`f`$ alcanza su máximo en el conjunto $`Q`$ de todas las potencias de primos. Estudiamos dos restricciones de soporte. Estudiamos también pesos trasladados. Identificamos una transición en la clase de primo mínimo 2 y mostramos que la maximalidad global persiste al cruzarla. La prioridad bibliográfica sigue en revisión.

#### Teorema.

Sea $`B`$ cuasi-primitivo y sea $`X\ge2`$, admitiendo $`X=\infty`$.

1.  Si $`B\subseteq Q\cup\{pq^j:p<q\text{ primos},\ j\ge1\}`$, entonces $`f(B\cap[2,X])\le f(Q\cap[2,X])`$.

2.  Si cada elemento de $`B`$ tiene a lo sumo dos factores primos contados con multiplicidad, la misma desigualdad vale con $`Q`$ reemplazado por el conjunto de primos y cuadrados de primos.

En ambos casos la igualdad exige coincidencia de los conjuntos hasta $`X`$.

#### Demostración.

Escribamos $`w(n)=1/(n\log n)`$. Usaremos, para cada primo $`p`$, la estimación
``` math
R_p=(\log p)\sum_{q>p\ {\rm primo}}\frac1{(q-1)\log(pq)}<1.
```
Agrupemos por primo mínimo $`p\le X`$. Si $`p`$ pertenece a $`B`$, dos ramas distintas encima de $`p`$ tendrían máximo común divisor $`p`$. Por tanto los restantes miembros de la clase pertenecen a la torre de $`p`$ o a una sola cadena $`pq^j`$. Si hay un elemento mixto, $`p^2<pq\le X`$ y el peso de la cadena completa es a lo sumo $`1/[p(q-1)\log(pq)]<w(p^2)`$. Si falta $`p`$, el peso de todos los mixtos es a lo sumo $`w(p)R_p<w(p)`$. Las potencias presentes siempre se comparan término a término con las admisibles hasta $`X`$. La misma comparación funciona si restringimos las potencias a $`p,p^2`$. Al sumar, cualquier clase diferente de la extremal introduce un déficit estricto. La suma de referencia converge por la cota de Rosser y Schoenfeld para los primos y por comparación geométrica para las potencias superiores. Las dos familias de referencia son cuasi-primitivas.

Para justificar la estimación, pongamos $`a=\log p`$, $`g(t)=1/[t\log(pt)]`$. Por sumación parcial, $`\sum_{q>p} g(q)=\int_p^\infty(\pi(t)-\pi(p))(-g'(t))\,dt`$. La fórmula (3.6) de Rosser y Schoenfeld da $`\pi(t)<1.25506t/\log t`$ para $`t>1`$. Como $`q/(q-1)\le1+1/p`$, al poner $`y=\log t`$ obtenemos
``` math
R_p<1.25506(1+1/p)a\int_a^\infty
 \frac{y+a+1}{y(y+a)^2}\,dy
=1.25506(1+1/p)\left(\log 2+\frac{\log2-1/2}{a}\right).
```
Para $`p\ge31`$ esto es menor que $`1.25506(32/31)(23/30)<1`$.

Para los diez primos restantes fijamos $`N=4096`$ y $`h(m)=\lfloor\log_2(m^{16})\rfloor`$. La suma hasta $`N`$ es a lo sumo $`\sum_{p<q\le N}(h(p)+1)/[(q-1)h(pq)]`$, sobre primos $`q`$. En la cola reemplazamos $`\log(pq)`$ por $`\log q`$ y $`q/(q-1)`$ por $`1+1/N`$. Aplicando la misma sumación parcial a $`1/(t\log t)`$ resulta la cota
``` math
1.25506(1+1/N)\frac{\log p}{\log N}\left(1+\frac1{2\log N}\right)
\le 1.25506(1+1/N)\frac{h(p)+1}{192}\frac{17}{16}.
```
En orden creciente de $`p`$ las cotas racionales totales redondeadas hacia arriba en milésimas son $`643,614,693,705,791,794,827,818,846,876`$. El certificado adjunto usa división de prueba hasta la raíz cuadrada y calcula $`h`$ por longitud binaria.

# Transición para el peso trasladado

Sean $`h\ge0`$, $`w_h(n)=1/[n(\log n+h)]`$, y $`\mathcal F`$ el soporte de la primera parte del teorema. Para cada primo $`p`$ sea $`C_p`$ la parte de $`\mathcal F`$ de primo mínimo $`p`$ y $`T_p=\{p,p^2,\dots\}`$. Definimos
``` math
D_p(h)=\sum_{q>p}\sum_{j\ge1}
 \frac{\log p+h}{q^j(\log p+h+j\log q)}
 \qquad(q\ \text{primo}).
```
Esta es exactamente la masa de los mixtos de $`C_p`$ dividida por $`w_h(p)`$.

#### Teorema.

Existe una única raíz $`h_p>0`$ de $`D_p(h_p)=1`$. La torre $`T_p`$ maximiza el peso en la clase $`C_p`$ para todo corte $`X`$ si y sólo si $`h\le h_p`$. Se tiene
``` math
\lim_{p\to\infty}\frac{h_p}{\log p}=e-2,\qquad
 \log 2<h_2< H_0:=\tfrac74\log2<h_p\quad(p>2).
```
Por tanto el primer cambio local ocurre en $`p=2`$.

#### Demostración.

Si $`p`$ está presente, cualquier cadena mixta pesa a lo sumo $`1/[p(q-1)(\log(pq)+h)]<w_h(p^2)`$. Si falta $`p`$, se pueden incluir simultáneamente todos los demás miembros de $`C_p`$: dos incomparables tienen máximo común divisor $`p`$. Por tanto $`D_p(h)>1`$ produce un competidor mejor ya en un corte finito. Si $`D_p(h)=1`$, el único empate adicional en la clase infinita es $`C_p\setminus\{p\}`$; todo corte finito pierde una cola positiva de mixtos. Para $`X<p`$ la clase truncada es vacía.

Cada sumando crece estrictamente en $`h`$ y en todo compacto $`0\le h\le K`$ está dominado por el correspondiente sumando en cero multiplicado por $`1+K/\log p`$. Así $`D_p`$ es continua y estrictamente creciente. El primer teorema y su estimación estricta dan $`D_p(0)<1`$. Al tender $`h`$ a infinito, sólo con $`j=1`$ se obtiene por convergencia monótona la serie divergente $`\sum_{q>p}1/q`$.

Para $`a=\log p`$, $`h=\lambda a`$ con $`\lambda\ge0`$ fijo, escribamos $`H=(1+\lambda)a`$. Los términos con $`j\ge2`$ suman como máximo $`\sum_{q>p}1/[q(q-1)]\le1/p`$. Para el resto, sumar por partes con $`g(t)=1/[t(H+\log t)]`$. El término de borde $`H\pi(p)g(p)`$ es $`O(1/a)`$. El teorema de los números primos permite reemplazar $`\pi(t)`$ por $`t/\log t`$ en la integral positiva con error relativo $`o(1)`$ uniforme para $`t\ge p`$. El término principal es
``` math
H\int_a^\infty\frac{dy}{y(H+y)}
 =\log(2+\lambda);
```
el término adicional lleva un factor $`1/(H+y)`$ y es $`O(1/a)`$. Así $`D_p(\lambda\log p)\to\log(2+\lambda)`$. Tomar $`\lambda`$ a ambos lados de $`e-2`$ y usar monotonía da el límite de $`h_p/\log p`$.

Para el mínimo se emplean las fórmulas (3.2) y (3.5) de Rosser y Schoenfeld, $`\pi(t)<(t/\log t)(1+3/(2\log t))`$ para $`t>1`$, y $`\pi(t)>t/\log t`$ para $`t\ge17`$. Si $`p\ge4096`$, con $`h=H_0`$ la sumación parcial y $`q/(q-1)\le1+1/p`$ dan
``` math
D_p(h)\le(1+1/p)(1+3/(2a))(1+1/(2a))\log(2+h/a)<0.973 .
```
En efecto $`a>8`$, $`h/a\le7/48`$ y $`\log(2+7/48)<0.77`$.

Para los primos restantes fijamos $`N=2^{16}`$ y separamos la parte $`q\le N`$ de la cola. Ponemos $`H=\log p+h`$ y $`u=H/\log N`$. En el tramo finito se mayoran los sumandos de cada $`q`$ por $`H/[(q-1)(H+\log q)]`$. La cola se acota superiormente por
``` math
(1+1/N)(1+3/(2\log N))(1+1/\log N)
\left(u-\frac{u^2}{2(1+u)}\right).
```
Se obtiene por sumación parcial, omitiendo el borde negativo y usando $`\log(1+u)\le u-u^2/[2(1+u)]`$. Para minorar en $`p=2`$ se retienen $`1\le j\le4`$ hasta $`N`$ y sólo $`j=1`$ después. Por (3.5) la cola aporta al menos $`(1-\pi(N)/N)u/(1+u)`$: se conserva el borde negativo y se usa $`\log(1+u)\ge u/(1+u)`$. El certificado `E2_umbral_trasladado.py` encierra los logaritmos en base dos entre dos múltiplos consecutivos de $`1/128`$ usando la longitud binaria de $`q^{128}`$. Redondea cada sumando finito hacia el lado indicado en unidades de $`10^{-9}`$. Da
``` math
D_2(\log2)\le .958,\quad D_2(H_0)\ge1.042,\quad
\max_{3\le p<4096}D_p(H_0)\le .967 .
```

#### Teorema.

Sea $`h_+=\min(H_0,h_2+1/100)>h_2`$. En todo $`0\le h\le h_+`$ y para todo $`2\le X\le\infty`$, las potencias de primos hasta $`X`$ siguen siendo el único extremizador global sobre $`\mathcal F`$ hasta $`X`$.

#### Demostración.

Para $`h<h_2`$ basta sumar los máximos locales estrictos. Supongamos $`h_2\le h\le h_+`$. Todas las clases impares siguen teniendo máximo único en sus torres. Para $`X<9`$ el único mixto posible es 6; pesa menos que 2, y si ambos están presentes falta 4, que también pesa más que 6. Para $`X\ge9`$, si 2 está presente, rige la comparación estricta de cadenas anterior. Si falta 2, el exceso posible de su clase sobre la torre truncada es a lo sumo
``` math
w_h(2)(D_2(h)-1)\le\frac{.01}{2(\log 2+h_2)^2}<.003 .
```
En efecto cada sumando en $`h`$ es a lo sumo su valor en $`h_2`$ multiplicado por $`(\log2+h)/(\log2+h_2)`$. Si falta 6, la cota de exceso disminuye en $`w_h(6)>.003`$, pues contaba todos los mixtos. Si 6 está presente y 3 falta, la clase de 3 tiene déficit de al menos $`.033w_h(3)>.004`$, aun truncada. Si 6 y 3 están presentes, no cabe ningún otro miembro de la clase de 3: es impar y tiene máximo común divisor 3 con 6. Falta entonces al menos el peso de 9, mayor que $`.003`$. En todos los casos con 2 ausente el déficit supera el posible exceso. La familia de referencia es admisible en cualquier corte.

Los contraejemplos de Laib–Mouli–Rezzoug y de Laib para parámetros mayores estudian la desigualdad trasladada global. Los umbrales aquí calculados caracterizan la comparación local sobre el soporte restringido $`\mathcal F`$. La determinación del primer cambio global en ese soporte queda abierta.


[Manuscrito LaTeX](E2-potencias.tex) · [Sección sobre los umbrales](umbral-por-clase.tex) · [Certificado del peso original](../computational/scripts/E2_certificado_racional.py) · [Certificado del peso trasladado](../computational/scripts/E2_umbral_trasladado.py)
