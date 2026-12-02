#ifndef UF_H
#define UF_H

/* Total de unidades federativas brasileiras (26 estados + Distrito Federal). */
#define TOTAL_UFS_BRASIL 27

typedef struct {
    int codigoUf;
    const char *sigla;
    const char *nome;
} UnidadeFederativa;

/**
 * Retorna um ponteiro para o vetor constante com todas as 27 UFs brasileiras
 * ordenadas alfabeticamente por nome. Se `quantidade` nao for NULL, recebe 27.
 */
const UnidadeFederativa *obterListaUfs(int *quantidade);

/**
 * Busca uma UF pelo seu codigo numerico IBGE de 2 digitos (ex.: 24 para RN).
 * Retorna NULL caso o codigo nao corresponda a nenhuma UF valida.
 */
const UnidadeFederativa *buscarUfPorCodigo(int codigoUf);

#endif
