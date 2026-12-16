# Challenge 1: derivada parcial del Error respecto a la pendiente

Alumno: Palacios Bustamante Julio Emiliano

## Planteamiento

Modelo: ŷᵢ = β₀ + β₁xᵢ

Error (suma de cuadrados de los residuos):

  E = Σᵢ₌₁ⁿ [yᵢ − (β₀ + β₁xᵢ)]²

Objetivo: calcular ∂E/∂β₁.

## Paso 1. Quitar el paréntesis interior

  E = Σ (yᵢ − β₀ − β₁xᵢ)²

## Paso 2. Usar la linealidad de la derivada

La derivada de una suma es la suma de las derivadas:

  ∂E/∂β₁ = Σ ∂/∂β₁ (yᵢ − β₀ − β₁xᵢ)²

## Paso 3. Regla de la cadena

Sea uᵢ = yᵢ − β₀ − β₁xᵢ. Entonces E = Σ uᵢ², y:

  ∂(uᵢ²)/∂β₁ = 2uᵢ · ∂uᵢ/∂β₁

## Paso 4. Derivar el término interior

Respecto a β₁, los valores yᵢ, β₀ y xᵢ son constantes:

  ∂uᵢ/∂β₁ = 0 − 0 − xᵢ = −xᵢ

## Paso 5. Sustituir

  ∂E/∂β₁ = Σ 2(yᵢ − β₀ − β₁xᵢ)(−xᵢ)

## Paso 6. Sacar las constantes de la suma

  **∂E/∂β₁ = −2 Σ xᵢ (yᵢ − β₀ − β₁xᵢ)**

---

## Complemento: de la derivada a la fórmula de β₁

### Paso 7. Igualar a cero para hallar el mínimo

  −2 Σ xᵢ (yᵢ − β₀ − β₁xᵢ) = 0

Se divide entre −2 y se distribuye:

  Σxᵢyᵢ − β₀Σxᵢ − β₁Σxᵢ² = 0   (ecuación normal 1)

### Paso 8. Usar la otra derivada

  ∂E/∂β₀ = −2 Σ (yᵢ − β₀ − β₁xᵢ) = 0

De ahí:

  Σyᵢ − nβ₀ − β₁Σxᵢ = 0

y se despeja:

  β₀ = ȳ − β₁x̄

### Paso 9. Sustituir β₀ en la ecuación normal 1 y despejar β₁

  β₁ = (nΣxᵢyᵢ − ΣxᵢΣyᵢ) / (nΣxᵢ² − (Σxᵢ)²)

Forma equivalente:

  β₁ = Σ(xᵢ − x̄)(yᵢ − ȳ) / Σ(xᵢ − x̄)²

### Comprobación con los datos del Hands-on 1

Datos: D = {(1,4), (2,7), (3,10), (4,13), (5,16)}

Sumas:
- n = 5
- Σx = 15
- Σy = 50
- Σxy = 180
- Σx² = 55

Cálculo:
- β₁ = (5·180 − 15·50) / (5·55 − 15²) = 150 / 50 = **3**
- β₀ = 10 − 3·3 = **1**
