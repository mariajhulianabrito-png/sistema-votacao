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