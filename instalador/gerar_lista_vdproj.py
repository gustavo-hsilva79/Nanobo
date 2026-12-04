#!/usr/bin/env python3
# Regenera a lista de arquivos do instalador (Nanobo.Instalador.vdproj) a
# partir dos recursos que o jogo carrega. Tambem grava instalador/lista-assets.txt,
# lido por montar_distribuicao.ps1 para montar dist\Nanobo com os mesmos arquivos.
#
# Uso, a partir da raiz do repositorio:
#   python instalador/gerar_lista_vdproj.py
#
# A lista sai dos literais "assets/..." do src/ mais as pastas novas do 3.0
# (salas, tiles, chefes, retratos, aderecos e fonts). Ficam de fora .gitkeep,
# fontes de edicao (.aseprite/.lua), documentacao (.md) e a arte legada que o
# jogo nao abre mais. As chaves ja existentes no .vdproj sao preservadas; as
# novas saem de um hash do caminho, entao a execucao e estavel.

import hashlib
import os
import re
import sys

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VDPROJ = os.path.join(RAIZ, "instalador", "Nanobo.Instalador.vdproj")
LISTA = os.path.join(RAIZ, "instalador", "lista-assets.txt")

# pastas do .vdproj que ja existem (chave do Folder, chave da Property)
APP_FOLDER = "_69AD510C554A580FBE2AB52AA2EE7BB0"
ASSETS_FOLDER = "_6FC06251B5995CD2B902474763006C66"
FOLDER_KEYS = {
    "assets": (ASSETS_FOLDER, "_A8E16B8931505F23885D14BA3C8FE9F3"),
    "assets/audio": ("_6922FABE57A95F04959DD4560E48A30A", "_F312F40BE2A75AB19068B9CCB31A54AA"),
    "assets/audio/music": ("_E195405F839155DA86325F3B8A3DDE05", "_BEAED4BCABD353A3B71B30B60926773A"),
    "assets/audio/sfx": ("_9CDA7424C42557499A5A5FE732DEBB11", "_C0628D6353DE5C06918A6949BF8ECC72"),
    "assets/backgrounds": ("_FAAF783BFE6C5121AD3977D7EF009363", "_FEE175EA16A2582EB0234500D778FD07"),
    # a pasta de sprites tem chave fixa no .vdproj original e nos testes
    "assets/sprites": ("_5DF0C4BEA26A5AF593979B99278D6248", "_81FD5301BFA9563893F7CB57F4340E39"),
}

# pastas cuja arte nova entra mesmo sem aparecer como literal no src/ (aderecos)
PASTAS_EXTRAS = [
    "assets/salas",
    "assets/sprites/tiles",
    "assets/sprites/chefes",
    "assets/sprites/retratos",
    "assets/sprites/aderecos",
    "assets/fonts",
]

# arte antiga que o 3.0 nao carrega mais; o retrato do Nanobo (retratos/nanobo.png)
# e atual e so o PNG parado da raiz de sprites fica de fora
LEGADO = re.compile(
    r"^(bacteria_gram_|celula_propria|virus_fase2|icone_laser_|"
    r"fundo_microscopico|parede_fase|porta\.png$|fundo\.wav$)"
)

# nao sao recursos de execucao
IGNORAR_EXT = (".gitkeep", ".aseprite", ".lua", ".md")


def eh_legado(rel):
    if rel == "assets/sprites/nanobo.png":
        return True

    return bool(LEGADO.match(os.path.basename(rel)))


def hash_key(prefixo, caminho):
    return "_" + hashlib.md5((prefixo + ":" + caminho).encode("utf-8")).hexdigest().upper()


def chave_pasta(caminho):
    # caminho relativo com "/" separando as pastas
    if caminho in FOLDER_KEYS:
        return FOLDER_KEYS[caminho]

    return (hash_key("folder", caminho), hash_key("property", caminho))


def recursos_do_src():
    """todos os assets citados entre aspas no codigo C"""
    achados = set()
    literal = re.compile(r'"(assets/[^"]+)"')

    for pasta, _, arquivos in os.walk(os.path.join(RAIZ, "src")):
        for nome in arquivos:
            if not nome.endswith((".c", ".h")):
                continue

            caminho = os.path.join(pasta, nome)

            with open(caminho, "r", encoding="utf-8", errors="replace") as arq:
                texto = arq.read()

            for achado in literal.finditer(texto):
                achados.add(achado.group(1))

    return achados


def recursos_das_pastas():
    """arquivos das pastas novas, mesmo os que ainda nao sao carregados (aderecos)"""
    achados = set()

    for pasta in PASTAS_EXTRAS:
        base = os.path.join(RAIZ, pasta)

        if not os.path.isdir(base):
            continue

        for pasta_atual, _, arquivos in os.walk(base):
            for nome in arquivos:
                completo = os.path.join(pasta_atual, nome)
                rel = os.path.relpath(completo, RAIZ).replace("\\", "/")
                achados.add(rel)

    return achados


def recursos_validos():
    candidatos = recursos_do_src() | recursos_das_pastas()
    validos = []

    for rel in candidatos:
        nome = os.path.basename(rel)

        if nome.endswith(IGNORAR_EXT) or eh_legado(rel):
            continue

        if not os.path.isfile(os.path.join(RAIZ, rel.replace("/", os.sep))):
            continue

        validos.append(rel)

    return sorted(set(validos))


def ler_linhas():
    with open(VDPROJ, "rb") as arq:
        bruto = arq.read()

    bom = bruto.startswith(b"\xef\xbb\xbf")

    if bom:
        bruto = bruto[3:]

    texto = bruto.decode("utf-8")
    linhas = texto.split("\r\n")

    return linhas, bom


def gravar_linhas(linhas, bom):
    texto = "\r\n".join(linhas)

    with open(VDPROJ, "wb") as arq:
        if bom:
            arq.write(b"\xef\xbb\xbf")

        arq.write(texto.encode("utf-8"))


CHAVE_BLOCO = re.compile(r'^\s*"\{[0-9A-Fa-f-]+\}:(_[0-9A-Fa-f]+)"\s*$')


def parse_arquivos(linhas):
    """SourcePath -> chave dos File blocks que apontam para dist\\Nanobo"""
    mapa = {}
    i = 0

    while i < len(linhas) - 1:
        encontrado = CHAVE_BLOCO.match(linhas[i])

        if not encontrado or linhas[i + 1].strip() != "{":
            i += 1
            continue

        chave = encontrado.group(1)
        origem = None
        j = i + 2
        nivel = 1

        while j < len(linhas):
            linha = linhas[j].strip()

            if linha == "{":
                nivel += 1
            elif linha == "}":
                nivel -= 1

                if nivel == 0:
                    break
            elif linha.startswith('"SourcePath" = "8:'):
                origem = linha[len('"SourcePath" = "8:'):-1]

            j += 1

        # o .vdproj guarda as barras duplicadas ("..\\dist\\Nanobo\\...")
        if origem and origem.startswith("..\\\\dist\\\\Nanobo\\\\"):
            rel = origem[len("..\\\\dist\\\\Nanobo\\\\"):].replace("\\\\", "/")
            mapa[rel] = chave

        i = j + 1

    return mapa


def achar_bloco(linhas, indice_cabecalho):
    """devolve (linha do '{', linha do '}') de um bloco cujo cabecalho e a linha dada"""
    i = indice_cabecalho

    while i < len(linhas) and linhas[i].strip() != "{":
        i += 1

    if i >= len(linhas):
        raise SystemExit("bloco sem '{' depois do cabecalho")

    abertura = i
    nivel = 0

    while i < len(linhas):
        linha = linhas[i].strip()

        if linha == "{":
            nivel += 1
        elif linha == "}":
            nivel -= 1

            if nivel == 0:
                return abertura, i

        i += 1

    raise SystemExit("bloco sem '}'")


def substituir_interno(linhas, abertura, fechamento, novo):
    return linhas[:abertura + 1] + novo + linhas[fechamento:]


ARQUIVOS_APP = [
    "Nanobo.exe",
    "allegro-5.2.dll",
    "allegro_acodec-5.2.dll",
    "allegro_audio-5.2.dll",
    "allegro_font-5.2.dll",
    "allegro_image-5.2.dll",
    "allegro_primitives-5.2.dll",
    "VCRUNTIME140.dll",
    # icone do jogo na raiz da instalacao, usado pelos atalhos (tutorial do instalador, 3.3)
    "icone.ico",
]


def bloco_arquivo(chave, rel, chave_pasta_destino):
    origem = "..\\\\dist\\\\Nanobo\\\\" + rel.replace("/", "\\\\")
    nome = os.path.basename(rel)

    return [
        '\t\t\t"{1FB2D0AE-D3B9-43D4-B9DD-F88EC61E35DE}:' + chave + '"',
        "\t\t\t{",
        '\t\t\t"SourcePath" = "8:' + origem + '"',
        '\t\t\t"TargetName" = "8:' + nome + '"',
        '\t\t\t"Tag" = "8:"',
        '\t\t\t"Folder" = "8:' + chave_pasta_destino + '"',
        '\t\t\t"Condition" = "8:"',
        '\t\t\t"Transitive" = "11:FALSE"',
        '\t\t\t"Vital" = "11:TRUE"',
        '\t\t\t"ReadOnly" = "11:FALSE"',
        '\t\t\t"Hidden" = "11:FALSE"',
        '\t\t\t"System" = "11:FALSE"',
        '\t\t\t"Permanent" = "11:FALSE"',
        '\t\t\t"SharedLegacy" = "11:FALSE"',
        '\t\t\t"PackageAs" = "3:1"',
        '\t\t\t"Register" = "3:1"',
        '\t\t\t"Exclude" = "11:FALSE"',
        '\t\t\t"IsDependency" = "11:FALSE"',
        '\t\t\t"IsolateTo" = "8:"',
        "\t\t\t}",
    ]


def bloco_pasta(nome, chave, prop, filhos):
    n = len(filhos) > 0
    out = [
        '\t\t\t"{9EF0B969-E518-4E46-987F-47570745A589}:' + chave + '"',
        "\t\t\t{",
        '\t\t\t"Name" = "8:' + nome + '"',
        '\t\t\t"AlwaysCreate" = "11:FALSE"',
        '\t\t\t"Condition" = "8:"',
        '\t\t\t"Transitive" = "11:FALSE"',
        '\t\t\t"Property" = "8:' + prop + '"',
        '\t\t\t    "Folders"',
        "\t\t\t    {",
    ]

    for filho in filhos:
        out.extend(filho)

    out.extend([
        "\t\t\t    }",
        "\t\t\t}",
    ])

    return out


def montar_arvore(caminhos):
    raiz = {}

    for caminho in caminhos:
        partes = caminho.split("/")
        no = raiz

        for parte in partes:
            no = no.setdefault(parte, {})

    return raiz


def gerar_pastas(no, prefixo):
    # devolve uma lista de blocos (cada bloco e uma lista de linhas), para o
    # bloco_pasta aninhar os filhos dentro do proprio "Folders"
    saida = []

    for nome in sorted(no):
        caminho = nome if not prefixo else prefixo + "/" + nome
        chave, prop = chave_pasta(caminho)
        saida.append(bloco_pasta(nome, chave, prop, gerar_pastas(no[nome], caminho)))

    return saida


def gerar_hierarquia(chaves):
    # um Entry externo (o primeiro, o exe) com os outros aninhados, como no original
    out = [
        '\t\t"Entry"',
        "\t\t{",
        '\t\t"MsmKey" = "8:' + chaves[0] + '"',
        '\t\t"OwnerKey" = "8:_UNDEFINED"',
        '\t\t"MsmSig" = "8:_UNDEFINED"',
    ]

    for chave in chaves[1:]:
        out.extend([
            '\t\t\t"Entry"',
            "\t\t\t{",
            '\t\t\t"MsmKey" = "8:' + chave + '"',
            '\t\t\t"OwnerKey" = "8:_UNDEFINED"',
            '\t\t\t"MsmSig" = "8:_UNDEFINED"',
            "\t\t\t}",
        ])

    out.append("\t\t}")
    return out


def main():
    recursos = recursos_validos()

    if not recursos:
        raise SystemExit("nenhum recurso encontrado")

    linhas, bom = ler_linhas()
    antigas = parse_arquivos(linhas)

    # chaves: preserva as que ja existem e gera por hash para os arquivos novos
    chaves_por_arquivo = {}

    for rel in ARQUIVOS_APP + recursos:
        chaves_por_arquivo[rel] = antigas.get(rel) or hash_key("file", rel)

    chaves = list(chaves_por_arquivo.values())

    if len(set(chaves)) != len(chaves):
        raise SystemExit("chave de arquivo repetida; revise o hash")

    # File blocks
    blocos = []

    for rel in ARQUIVOS_APP:
        blocos.extend(bloco_arquivo(chaves_por_arquivo[rel], rel, APP_FOLDER))

    for rel in recursos:
        pasta = os.path.dirname(rel)
        chave, _ = chave_pasta(pasta)
        blocos.extend(bloco_arquivo(chaves_por_arquivo[rel], rel, chave))

    # Hierarchy
    hierarquia = gerar_hierarquia(chaves)

    # Folder tree dentro de assets
    destinos = set()

    for rel in recursos:
        pasta = os.path.dirname(rel)

        while pasta and pasta != "assets":
            destinos.add(pasta)
            pasta = os.path.dirname(pasta)

    arvore = montar_arvore(destinos)
    pastas = []

    for bloco in gerar_pastas(arvore.get("assets", {}), "assets"):
        pastas.extend(bloco)

    # substituicoes: Hierarchy, File e a arvore de pastas do assets
    i = 0

    while i < len(linhas):
        if linhas[i].strip() == '"Hierarchy"':
            abertura, fechamento = achar_bloco(linhas, i)
            linhas = substituir_interno(linhas, abertura, fechamento, hierarquia)
            break

        i += 1

    i = 0

    while i < len(linhas):
        if linhas[i].strip() == '"File"':
            abertura, fechamento = achar_bloco(linhas, i)
            linhas = substituir_interno(linhas, abertura, fechamento, blocos)
            break

        i += 1

    # a pasta assets: troca so o bloco "Folders" dentro dela
    i = 0

    while i < len(linhas):
        if linhas[i].strip() == '"{9EF0B969-E518-4E46-987F-47570745A589}:' + ASSETS_FOLDER + '"':
            abertura, fechamento = achar_bloco(linhas, i)

            j = abertura

            while j < fechamento:
                if linhas[j].strip() == '"Folders"':
                    f_abre, f_fecha = achar_bloco(linhas, j)
                    linhas = substituir_interno(linhas, f_abre, f_fecha, pastas)
                    break

                j += 1

            break

        i += 1

    gravar_linhas(linhas, bom)

    with open(LISTA, "wb") as arq:
        arq.write("\r\n".join(recursos).encode("utf-8") + b"\r\n")

    print("arquivos de aplicacao: %d" % len(ARQUIVOS_APP))
    print("recursos: %d" % len(recursos))
    print("vdproj: %s" % VDPROJ)
    print("lista: %s" % LISTA)


if __name__ == "__main__":
    main()
