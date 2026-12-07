from flask import Flask, render_template, request, jsonify
from motor import MotorVotacao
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
    return render_template("index.html")


@app.route("/urna")
def urna():
    return render_template("urna.html")


@app.route("/apuracao")
def apuracao():
    return render_template("apuracao.html")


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