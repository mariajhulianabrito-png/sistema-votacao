# =====================================
# INTEGRACAO COM O CODIGO C
# =====================================

import ctypes
from pathlib import Path
from threading import RLock


# Localiza a biblioteca dinamica em C
BASE_DIR = Path(__file__).resolve().parent

lib = ctypes.CDLL(
    str(BASE_DIR / "libvotacao.so")
)


# Tipos utilizados na comunicacao
Ponteiro = ctypes.c_void_p
Inteiro = ctypes.c_int
Texto = ctypes.c_char_p


# Configura as funcoes implementadas em C
def configurar_funcao(nome, argumentos, retorno):
    funcao = getattr(lib, nome)
    funcao.argtypes = argumentos
    funcao.restype = retorno


configurar_funcao(
    "criar_sistema", [], Ponteiro
)

configurar_funcao(
    "cadastrar_eleitor",
    [Ponteiro, Inteiro, Texto, Inteiro, Inteiro],
    Inteiro
)

configurar_funcao(
    "cadastrar_candidato",
    [Ponteiro, Inteiro, Texto, Texto],
    Inteiro
)

configurar_funcao(
    "iniciar_eleicao",
    [Ponteiro],
    Inteiro
)

configurar_funcao(
    "chamar_proximo_eleitor",
    [Ponteiro],
    Inteiro
)

configurar_funcao(
    "computar_voto",
    [Ponteiro, Inteiro],
    Inteiro
)

configurar_funcao(
    "encerrar_eleicao",
    [Ponteiro],
    Inteiro
)

configurar_funcao(
    "quantidade_espera",
    [Ponteiro],
    Inteiro
)

configurar_funcao(
    "calcular_prioridade",
    [Inteiro, Inteiro],
    Inteiro
)

configurar_funcao(
    "eleitor_cadastrado",
    [Ponteiro, Inteiro],
    Inteiro
)

configurar_funcao(
    "exibir_resultados",
    [Ponteiro],
    None
)

configurar_funcao(
    "liberar_sistema",
    [Ponteiro],
    None
)


# Classe responsavel pelo motor eleitoral
class MotorVotacao:

    def __init__(self):
        self.lock = RLock()
        self.sistema = lib.criar_sistema()

        if not self.sistema:
            raise MemoryError(
                "Erro ao inicializar o sistema eleitoral."
            )

    # Executa uma funcao em C com acesso sincronizado
    def executar(self, funcao, *args):
        with self.lock:

            if not self.sistema:
                raise RuntimeError(
                    "Sistema eleitoral indisponivel."
                )

            return funcao(self.sistema, *args)

    # Cadastro de candidatos
    def cadastrar_candidato(self, numero, nome, partido):
        return bool(self.executar(
            lib.cadastrar_candidato,
            numero,
            nome.encode("utf-8"),
            partido.encode("utf-8")
        ))

    # Cadastro de eleitores
    def cadastrar_eleitor(
        self, id, nome, idade, preferencial=False
    ):
        return bool(self.executar(
            lib.cadastrar_eleitor,
            id,
            nome.encode("utf-8"),
            idade,
            int(preferencial)
        ))

    # Inicia a eleicao
    def iniciar_eleicao(self):
        return bool(self.executar(
            lib.iniciar_eleicao
        ))

    # Chama o proximo eleitor
    def chamar_eleitor(self):
        return bool(self.executar(
            lib.chamar_proximo_eleitor
        ))

    # Registra o voto
    def votar(self, numero):
        return bool(self.executar(
            lib.computar_voto,
            numero
        ))

    # Encerra a eleicao
    def encerrar_eleicao(self):
        return bool(self.executar(
            lib.encerrar_eleicao
        ))

    # Quantidade de eleitores aguardando
    def quantidade_espera(self):
        return self.executar(
            lib.quantidade_espera
        )

    # Verifica cadastro duplicado
    def eleitor_cadastrado(self, id):
        return bool(self.executar(
            lib.eleitor_cadastrado,
            id
        ))

    # Calcula prioridade diretamente em C
    def calcular_prioridade(
        self, idade, preferencial=False
    ):
        return lib.calcular_prioridade(
            idade,
            int(preferencial)
        )

    # Exibe os resultados no terminal
    def exibir_resultados(self):
        self.executar(
            lib.exibir_resultados
        )

    # Libera a memoria alocada em C
    def fechar(self):
        with self.lock:

            if self.sistema:
                lib.liberar_sistema(self.sistema)
                self.sistema = None

    # Permite utilizar a classe com with
    def __enter__(self):
        return self

    def __exit__(self, tipo, valor, traceback):
        self.fechar()

            # Retorna os dados gerais da eleicao
    def obter_status(self):

        with self.lock:

            return {
                "estado": self.executar(lib.obter_estado),

                "total_eleitores": self.executar(
                    lib.obter_total_eleitores
                ),

                "total_votantes": self.executar(
                    lib.obter_total_votantes
                ),

                "votos_validos": self.executar(
                    lib.obter_votos_validos
                ),

                "votos_brancos": self.executar(
                    lib.obter_votos_brancos
                ),

                "votos_nulos": self.executar(
                    lib.obter_votos_nulos
                ),

                "fila_comum": self.executar(
                    lib.obter_tamanho_fila_comum
                ),

                "fila_prioritaria": self.executar(
                    lib.obter_tamanho_fila_prioritaria
                ),

                "cabine_ocupada": bool(self.executar(
                    lib.obter_cabine_ocupada
                )),

                "eleitor_atual": self.executar(
                    lib.obter_eleitor_atual
                ).decode("utf-8", errors="replace")
            }

    # Retorna o ranking produzido em C
    def obter_ranking(self):

        with self.lock:

            quantidade = self.executar(
                lib.obter_total_candidatos
            )

            validos = self.executar(
                lib.obter_votos_validos
            )

            candidatos = []

            for i in range(quantidade):

                votos = self.executar(
                    lib.obter_votos_candidato, i
                )

                candidatos.append({
                    "posicao": i + 1,

                    "numero": self.executar(
                        lib.obter_numero_candidato, i
                    ),

                    "nome": self.executar(
                        lib.obter_nome_candidato, i
                    ).decode("utf-8", errors="replace"),

                    "partido": self.executar(
                        lib.obter_partido_candidato, i
                    ).decode("utf-8", errors="replace"),

                    "votos": votos,

                    "percentual": round(
                        votos / validos * 100, 2
                    ) if validos else 0
                })

            return candidatos

            # Configura as novas funcoes de consulta
consultas_inteiras = [
    "obter_estado",
    "obter_total_eleitores",
    "obter_total_votantes",
    "obter_votos_validos",
    "obter_votos_brancos",
    "obter_votos_nulos",
    "obter_tamanho_fila_comum",
    "obter_tamanho_fila_prioritaria",
    "obter_cabine_ocupada",
    "obter_total_candidatos"
]

for nome in consultas_inteiras:
    configurar_funcao(
        nome, [Ponteiro], Inteiro
    )

configurar_funcao(
    "obter_eleitor_atual",
    [Ponteiro],
    Texto
)

configurar_funcao(
    "obter_numero_candidato",
    [Ponteiro, Inteiro],
    Inteiro
)

configurar_funcao(
    "obter_nome_candidato",
    [Ponteiro, Inteiro],
    Texto
)

configurar_funcao(
    "obter_partido_candidato",
    [Ponteiro, Inteiro],
    Texto
)

configurar_funcao(
    "obter_votos_candidato",
    [Ponteiro, Inteiro],
    Inteiro
)

# =====================================
# APLICACAO WEB
# =====================================

from flask import Flask, render_template, request, jsonify
import atexit

app = Flask(__name__)

# Limita o tamanho das requisicoes
app.config["MAX_CONTENT_LENGTH"] = 16384

# Inicializa o motor eleitoral em C
motor = MotorVotacao()

# Libera a memoria ao encerrar o servidor
atexit.register(motor.fechar)


def resposta(sucesso, mensagem):
    return jsonify({
        "sucesso": sucesso,
        "mensagem": mensagem
    }), 200 if sucesso else 400


def dados_json():
    dados = request.get_json(silent=True)

    if not isinstance(dados, dict):
        raise ValueError("Dados invalidos.")

    return dados


def inteiro(dados, campo, minimo, maximo):
    valor = dados[campo]

    if type(valor) is not int:
        raise ValueError("Informe um numero inteiro.")

    if not minimo <= valor <= maximo:
        raise ValueError("Numero fora do intervalo.")

    return valor


def texto(dados, campo):
    valor = dados[campo]

    if not isinstance(valor, str):
        raise ValueError("Texto invalido.")

    valor = valor.strip()

    if not valor or "\x00" in valor:
        raise ValueError("Texto invalido.")

    return valor


@app.errorhandler(ValueError)
@app.errorhandler(KeyError)
def erro_dados(erro):
    return resposta(False, "Dados invalidos ou incompletos.")


# =====================================
# PAGINAS DA APLICACAO
# =====================================

@app.route("/")
def index():
    return render_template("index.html", pagina="painel", titulo="Painel do Mesário")


@app.route("/urna")
def urna():
    return render_template("index.html", pagina="urna", titulo="Urna Eletrônica")


@app.route("/apuracao")
def apuracao():
    return render_template("index.html", pagina="apuracao", titulo="Apuração")


# =====================================
# CONSULTAS DO SISTEMA
# =====================================

@app.route("/api/status")
def status():
    return jsonify(motor.obter_status())


@app.route("/api/ranking")
def ranking():
    return jsonify(motor.obter_ranking())


@app.route("/api/painel")
def painel():
    with motor.lock:
        return jsonify({
            "status": motor.obter_status(),
            "ranking": motor.obter_ranking()
        })


# =====================================
# CADASTRO DE CANDIDATOS
# =====================================

@app.route("/api/candidatos", methods=["POST"])
def cadastrar_candidato():

    dados = dados_json()

    numero = inteiro(dados, "numero", 10, 99)
    nome = texto(dados, "nome")
    partido = texto(dados, "partido")

    sucesso = motor.cadastrar_candidato(
        numero, nome, partido
    )

    return resposta(
        sucesso,
        "Candidato cadastrado com sucesso!"
        if sucesso else
        "Nao foi possivel cadastrar o candidato."
    )


# =====================================
# CADASTRO DE ELEITORES
# =====================================

@app.route("/api/eleitores", methods=["POST"])
def cadastrar_eleitor():

    dados = dados_json()

    id_eleitor = inteiro(
        dados, "id", 1, 2147483647
    )

    nome = texto(dados, "nome")
    idade = inteiro(dados, "idade", 16, 130)

    preferencial = dados.get(
        "preferencial", False
    )

    if type(preferencial) is not bool:
        raise ValueError("Prioridade invalida.")

    with motor.lock:

        sucesso = motor.cadastrar_eleitor(
            id_eleitor,
            nome,
            idade,
            preferencial
        )

        if not sucesso:
            return resposta(
                False,
                "Eleitor duplicado ou cadastro invalido."
            )

        prioridade = motor.calcular_prioridade(
            idade, preferencial
        )

    return jsonify({
        "sucesso": True,
        "mensagem": "Eleitor cadastrado!",
        "prioridade": prioridade
    })


# =====================================
# CONTROLE DA ELEICAO
# =====================================

@app.route("/api/iniciar", methods=["POST"])
def iniciar():

    sucesso = motor.iniciar_eleicao()

    return resposta(
        sucesso,
        "Eleicao iniciada!"
        if sucesso else
        "Nao foi possivel iniciar a eleicao."
    )


@app.route("/api/chamar", methods=["POST"])
def chamar():

    with motor.lock:

        sucesso = motor.chamar_eleitor()

        if not sucesso:
            return resposta(
                False,
                "Fila vazia, cabine ocupada ou eleicao indisponivel."
            )

        return jsonify({
            "sucesso": True,
            "mensagem": "Eleitor autorizado a votar!",
            "status": motor.obter_status()
        })


@app.route("/api/votar", methods=["POST"])
def votar():

    dados = dados_json()

    numero = inteiro(dados, "numero", -1, 99)

    sucesso = motor.votar(numero)

    return resposta(
        sucesso,
        "Voto registrado com sucesso!"
        if sucesso else
        "Votacao nao autorizada."
    )


@app.route("/api/encerrar", methods=["POST"])
def encerrar():

    sucesso = motor.encerrar_eleicao()

    return resposta(
        sucesso,
        "Eleicao encerrada!"
        if sucesso else
        "Nao foi possivel encerrar a eleicao."
    )


# =====================================
# INICIALIZACAO DO SERVIDOR
# =====================================

if __name__ == "__main__":

    app.run(
        host="0.0.0.0",
        port=5000,
        debug=False,
        use_reloader=False
    )