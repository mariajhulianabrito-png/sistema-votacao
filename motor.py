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