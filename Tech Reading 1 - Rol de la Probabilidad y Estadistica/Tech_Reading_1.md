# Tech Reading 1: el papel de la Probabilidad y la Estadística

Alumno: Palacios Bustamante Julio Emiliano

## Idea central

La Probabilidad modela la incertidumbre. La Estadística aprende de los datos. Juntas son la base matemática de los sistemas que predicen o deciden con información incompleta.

## Por campo

| Campo | Dónde aparecen |
|---|---|
| Machine Learning | Un modelo es una función ajustada a datos. La regresión lineal minimiza un error cuadrático, que es una estimación estadística. Los clasificadores dan probabilidades (Naive Bayes, regresión logística). Para validar se usan muestreo, varianza y sesgo. |
| Deep Learning | La salida softmax es una distribución de probabilidad. La pérdida de entropía cruzada viene de la máxima verosimilitud. Los pesos se inician al azar, el dropout es aleatorio y el descenso de gradiente es estocástico. |
| Data Science | Se usan estadística descriptiva (media, mediana, dispersión), tablas de frecuencia, pruebas de hipótesis, intervalos de confianza y pruebas A/B. |
| Big Data Analytics | Se trabaja con muestreo de grandes volúmenes, estimadores aproximados, detección de anomalías por desviaciones de la media y correlación entre variables. |
| Robótica inteligente | El robot estima su posición bajo ruido con filtros de Kalman y de partículas. Los sensores se modelan con distribuciones normales. La planificación se hace bajo incertidumbre. |
| UAV (drones) | La fusión de sensores (GPS e IMU) es un problema de estimación probabilística. También se aplican a la navegación con ruido, la detección de objetos con niveles de confianza y el cálculo del riesgo de una misión. |

## Conexión con el curso

- **Hands-on 1 a 3** (regresión lineal simple): son el modelo predictivo más básico del Machine Learning.
- **Hands-on 4** (tablas de frecuencia): es la estadística descriptiva con la que empieza todo análisis de datos.
- **Hands-on 5** (probabilidad marginal, conjunta y condicional): es la base del teorema de Bayes y de los clasificadores probabilísticos.
