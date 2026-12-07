// PAINEL DO MESARIO

if (window.location.pathname === '/') {

const elemento = id => document.getElementById(id);

let temporizador;
let enviando = false;
let consultando = false;

function mostrarMensagem(texto, erro = false) {

    const caixa = elemento("mensagem");

    caixa.textContent = texto;
    caixa.className = erro ? "mensagem erro" : "mensagem";
    caixa.hidden = false;

    clearTimeout(temporizador);

    temporizador = setTimeout(() => {
        caixa.hidden = true;
    }, 5000);
}


// Envia solicitacoes ao servidor Flask
async function requisicao(rota, dados = {}) {

    const resposta = await fetch(rota, {
        method: "POST",
        headers: {
            "Content-Type": "application/json"
        },
        body: JSON.stringify(dados)
    });

    const resultado = await resposta.json();

    if (!resposta.ok || !resultado.sucesso) {
        throw new Error(
            resultado.mensagem || "Falha na operação."
        );
    }

    return resultado;
}


// Atualiza os dados recebidos do motor em C
async function atualizarPainel() {

    if (consultando) return;

    consultando = true;

    try {

        const resposta = await fetch("/api/status", {
            cache: "no-store"
        });

        if (!resposta.ok) {
            throw new Error("Falha na conexão.");
        }

        const dados = await resposta.json();

        elemento("conexao").textContent = "● Motor C conectado";

        elemento("total-eleitores").textContent =
            dados.total_eleitores;

        elemento("total-votantes").textContent =
            dados.total_votantes;

        elemento("fila-comum").textContent =
            dados.fila_comum;

        elemento("fila-prioritaria").textContent =
            dados.fila_prioritaria;

        elemento("espera-comum").textContent =
            dados.fila_comum;

        elemento("espera-prioritaria").textContent =
            dados.fila_prioritaria;

        const estados = {
            0: "Aguardando início",
            1: "Eleição em andamento",
            2: "Eleição encerrada"
        };

        elemento("estado").textContent =
            estados[dados.estado] || "Indisponível";

        const cabine = elemento("cabine");

        if (dados.cabine_ocupada) {

            cabine.classList.add("ocupada");

            elemento("cabine-status").textContent =
                "Cabine ocupada";

            elemento("eleitor-atual").textContent =
                "Eleitor autorizado: " + dados.eleitor_atual;

        } else {

            cabine.classList.remove("ocupada");

            elemento("cabine-status").textContent =
                "Cabine disponível";

            elemento("eleitor-atual").textContent =
                "Aguardando o próximo eleitor.";

        }

    } catch (erro) {

        elemento("conexao").textContent =
            "● Motor eleitoral desconectado";

    } finally {

        consultando = false;

    }
}


// Executa comandos do mesario
async function acao(rota, dados = {}) {

    if (enviando) return false;

    enviando = true;

    try {

        const resultado = await requisicao(rota, dados);

        mostrarMensagem(resultado.mensagem);

        await atualizarPainel();

        return true;

    } catch (erro) {

        mostrarMensagem(erro.message, true);

        return false;

    } finally {

        enviando = false;

    }
}


// Cadastro de eleitores
elemento("form-eleitor").addEventListener(
    "submit",
    async evento => {

        evento.preventDefault();

        const dados = {
            id: Number(elemento("id-eleitor").value),
            nome: elemento("nome-eleitor").value.trim(),
            idade: Number(elemento("idade").value),
            preferencial: elemento("preferencial").checked
        };

        const sucesso = await acao(
            "/api/eleitores", dados
        );

        if (sucesso) {
            evento.target.reset();
        }

    }
);


// Cadastro de candidatos
elemento("form-candidato").addEventListener(
    "submit",
    async evento => {

        evento.preventDefault();

        const dados = {
            numero: Number(
                elemento("numero-candidato").value
            ),
            nome: elemento("nome-candidato").value.trim(),
            partido: elemento("partido").value.trim()
        };

        const sucesso = await acao(
            "/api/candidatos", dados
        );

        if (sucesso) {
            evento.target.reset();
        }

    }
);


// Confirma o encerramento da eleicao
function encerrarEleicao() {

    if (confirm("Deseja realmente encerrar a eleição?")) {
        acao("/api/encerrar");
    }

}


// Atualiza o painel automaticamente a cada segundo
atualizarPainel();

setInterval(atualizarPainel, 1000);

window.acao = acao;
window.encerrarEleicao = encerrarEleicao;
}

// URNA ELETRONICA

if (window.location.pathname === '/urna') {

// ==========================================
// VARIAVEIS DE CONTROLE DA URNA
// ==========================================

let numeroDigitado = "";
let votoBranco = false;
let urnaLiberada = false;
let enviandoVoto = false;
let exibindoFim = false;
let atualizando = false;
let candidatos = [];


// ==========================================
// ELEMENTOS DO HTML
// ==========================================

const statusUrna = document.getElementById("statusUrna");
const telaEspera = document.getElementById("telaEspera");
const telaVotacao = document.getElementById("telaVotacao");
const telaFim = document.getElementById("telaFim");

const digito1 = document.getElementById("digito1");
const digito2 = document.getElementById("digito2");

const nomeCandidato = document.getElementById("nomeCandidato");
const partidoCandidato = document.getElementById("partidoCandidato");
const tipoVoto = document.getElementById("tipoVoto");

const mensagem = document.getElementById("mensagem");


// ==========================================
// CONTROLE DAS TELAS
// ==========================================

function mostrarTela(tela) {

    telaEspera.hidden = true;
    telaVotacao.hidden = true;
    telaFim.hidden = true;

    tela.hidden = false;

}


// ==========================================
// MENSAGENS DO SISTEMA
// ==========================================

function mostrarMensagem(texto, tipo = "") {

    mensagem.textContent = texto;
    mensagem.className = "mensagem " + tipo;

}


// ==========================================
// BLOQUEIO DOS BOTOES
// ==========================================

function controlarBotoes() {

    const botoes = document.querySelectorAll(
        ".teclado button, .acoes button"
    );

    botoes.forEach(botao => {

        botao.disabled =
            !urnaLiberada ||
            enviandoVoto ||
            exibindoFim;

    });

}


// ==========================================
// LIMPAR VOTACAO
// ==========================================

function limparVoto() {

    numeroDigitado = "";
    votoBranco = false;

    digito1.textContent = "";
    digito2.textContent = "";

    nomeCandidato.textContent = "";
    partidoCandidato.textContent = "";
    tipoVoto.textContent = "";

}


// ==========================================
// ATUALIZAR NUMERO E CANDIDATO
// ==========================================

function atualizarNumero() {

    digito1.textContent = numeroDigitado[0] || "";
    digito2.textContent = numeroDigitado[1] || "";

    nomeCandidato.textContent = "";
    partidoCandidato.textContent = "";
    tipoVoto.textContent = "";

    if (numeroDigitado.length !== 2) {

        return;

    }

    const numero = Number(numeroDigitado);

    const candidato = candidatos.find(
        item => Number(item.numero) === numero
    );

    if (candidato) {

        nomeCandidato.textContent = candidato.nome;
        partidoCandidato.textContent = candidato.partido;

    } else {

        tipoVoto.textContent = "VOTO NULO";

    }

}


// ==========================================
// DIGITAR NUMERO
// ==========================================

function digitar(numero) {

    if (
        !urnaLiberada ||
        enviandoVoto ||
        exibindoFim ||
        votoBranco
    ) {

        return;

    }

    if (numeroDigitado.length >= 2) {

        return;

    }

    numeroDigitado += String(numero);

    atualizarNumero();

    mostrarMensagem("");

}


// ==========================================
// VOTO BRANCO
// ==========================================

function votarBranco() {

    if (!urnaLiberada || enviandoVoto || exibindoFim) {

        return;

    }

    limparVoto();

    votoBranco = true;

    tipoVoto.textContent = "VOTO EM BRANCO";

    mostrarMensagem(
        "Pressione CONFIRMA para registrar o voto."
    );

}


// ==========================================
// CORRIGIR VOTO
// ==========================================

function corrigir() {

    if (!urnaLiberada || enviandoVoto || exibindoFim) {

        return;

    }

    limparVoto();

    mostrarMensagem("");

}


// ==========================================
// SOM DE CONFIRMACAO
// ==========================================

function tocarSom() {

    try {

        const AudioContext =
            window.AudioContext ||
            window.webkitAudioContext;

        const audio = new AudioContext();

        const oscilador = audio.createOscillator();
        const volume = audio.createGain();

        oscilador.connect(volume);
        volume.connect(audio.destination);

        oscilador.type = "sine";
        oscilador.frequency.value = 850;

        volume.gain.value = 0.15;

        oscilador.start();

        oscilador.stop(audio.currentTime + 0.4);

        oscilador.onended = () => audio.close();

    } catch (erro) {

        console.log("Som indisponivel.");

    }

}


// ==========================================
// CONFIRMAR VOTO
// ==========================================

async function confirmarVoto() {

    if (!urnaLiberada || enviandoVoto || exibindoFim) {

        return;

    }

    if (!votoBranco && numeroDigitado.length !== 2) {

        mostrarMensagem(
            "Digite os dois numeros do candidato.",
            "erro"
        );

        return;

    }

    let numero;

    if (votoBranco) {

        numero = 0;

    } else {

        numero = Number(numeroDigitado);

        if (numero < 10) {

            numero = -1;

        }

    }

    enviandoVoto = true;

    controlarBotoes();

    try {

        const resposta = await fetch("/api/votar", {

            method: "POST",

            headers: {

                "Content-Type": "application/json"

            },

            body: JSON.stringify({

                numero: numero

            })

        });

        const dados = await resposta.json();

        if (!resposta.ok || !dados.sucesso) {

            mostrarMensagem(
                dados.mensagem || "Votacao nao autorizada.",
                "erro"
            );

            return;

        }

        urnaLiberada = false;
        exibindoFim = true;

        limparVoto();

        mostrarTela(telaFim);

        mostrarMensagem(
            "Voto registrado com sucesso!",
            "sucesso"
        );

        statusUrna.textContent = "Votacao concluida";

        statusUrna.classList.remove("liberada");

        tocarSom();

        setTimeout(() => {

            exibindoFim = false;

            mostrarTela(telaEspera);

            mostrarMensagem("");

            atualizarUrna();

        }, 3000);

    } catch (erro) {

        mostrarMensagem(
            "Erro de comunicacao com o servidor.",
            "erro"
        );

    } finally {

        enviandoVoto = false;

        controlarBotoes();

    }

}


// ==========================================
// CONSULTAR AUTORIZACAO DO MESARIO
// ==========================================

async function atualizarUrna() {

    if (atualizando || enviandoVoto || exibindoFim) {

        return;

    }

    atualizando = true;

    try {

        const resposta = await fetch("/api/painel", {
            cache: "no-store"
        });

        if (!resposta.ok) {

            throw new Error("Servidor indisponivel.");

        }

        const dados = await resposta.json();

        if (enviandoVoto || exibindoFim) {

            return;

        }

        const status = dados.status;

        candidatos = dados.ranking || [];

        const autorizada =
            status.estado === 1 &&
            Boolean(status.cabine_ocupada);

        if (autorizada) {

            if (!urnaLiberada) {

                limparVoto();

                mostrarMensagem("");

            }

            urnaLiberada = true;

            mostrarTela(telaVotacao);

            statusUrna.textContent =
                "Urna liberada para votacao";

            statusUrna.classList.add("liberada");

            if (!votoBranco) {

                atualizarNumero();

            }

        } else {

            urnaLiberada = false;

            limparVoto();

            mostrarTela(telaEspera);

            statusUrna.classList.remove("liberada");

            if (status.estado === 2) {

                statusUrna.textContent =
                    "Eleicao encerrada";

            } else {

                statusUrna.textContent =
                    "Aguardando autorizacao do mesario";

            }

        }

    } catch (erro) {

        urnaLiberada = false;

        mostrarTela(telaEspera);

        statusUrna.classList.remove("liberada");

        statusUrna.textContent =
            "Sem comunicacao com o servidor";

    } finally {

        atualizando = false;

        controlarBotoes();

    }

}


// ==========================================
// INICIALIZACAO DA URNA
// ==========================================

mostrarTela(telaEspera);

controlarBotoes();

atualizarUrna();

setInterval(atualizarUrna, 1000);

window.digitar = digitar;
window.votarBranco = votarBranco;
window.corrigir = corrigir;
window.confirmarVoto = confirmarVoto;
}


/* =====================================
   APURACAO DOS VOTOS
   ===================================== */

if (window.location.pathname === "/apuracao") {

    const elemento = (id) => document.getElementById(id);

    const estados = {
        0: "Aguardando início",
        1: "Eleição em andamento",
        2: "Eleição encerrada"
    };

    function formatarPercentual(valor) {

        return Number(valor).toLocaleString("pt-BR", {
            minimumFractionDigits: 2,
            maximumFractionDigits: 2
        }) + "%";

    }

    function atualizarIndicadores(status) {

        elemento("estado-apuracao").textContent =
            estados[status.estado] || "Indisponível";

        elemento("ap-total-eleitores").textContent =
            status.total_eleitores;

        elemento("ap-total-votantes").textContent =
            status.total_votantes;

        elemento("ap-validos").textContent =
            status.votos_validos;

        elemento("ap-brancos").textContent =
            status.votos_brancos;

        elemento("ap-nulos").textContent =
            status.votos_nulos;

        const participacao = status.total_eleitores > 0
            ? status.total_votantes /
              status.total_eleitores * 100
            : 0;

        elemento("ap-participacao").textContent =
            formatarPercentual(participacao);

    }

    function criarElemento(tag, classe, texto) {

        const item = document.createElement(tag);

        if (classe) {
            item.className = classe;
        }

        if (texto !== undefined) {
            item.textContent = texto;
        }

        return item;

    }

    function atualizarRanking(candidatos) {

        const ranking = elemento("ranking-candidatos");

        ranking.replaceChildren();

        if (candidatos.length === 0) {

            ranking.textContent =
                "Nenhum candidato cadastrado.";

            return;

        }

        candidatos.forEach((candidato) => {

            const item = criarElemento(
                "div", "ranking-item"
            );

            const posicao = criarElemento(
                "div",
                "ranking-posicao",
                candidato.posicao + "º"
            );

            const dados = criarElemento("div");

            const nome = criarElemento(
                "div",
                "ranking-nome",
                candidato.nome
            );

            const partido = criarElemento(
                "div",
                "ranking-partido",
                "Número " + candidato.numero +
                " | " + candidato.partido
            );

            const barra = criarElemento(
                "div", "barra-ranking"
            );

            const preenchimento = criarElemento(
                "div", "barra-preenchimento"
            );

            preenchimento.style.width =
                Math.max(0, Math.min(
                    100, Number(candidato.percentual)
                )) + "%";

            barra.appendChild(preenchimento);

            dados.append(nome, partido, barra);

            const votos = criarElemento(
                "div", "ranking-votos"
            );

            votos.append(

                criarElemento(
                    "strong",
                    "",
                    formatarPercentual(
                        candidato.percentual
                    )
                ),

                criarElemento(
                    "small",
                    "",
                    candidato.votos + " voto(s)"
                )

            );

            item.append(posicao, dados, votos);

            ranking.appendChild(item);

        });

    }

    function atualizarResultado(status, candidatos) {

        const resultado = elemento("resultado-final");
        const vencedor = elemento("vencedor");

        resultado.hidden = status.estado !== 2;

        vencedor.replaceChildren();

        if (status.estado !== 2) {
            return;
        }

        if (
            candidatos.length === 0 ||
            status.votos_validos === 0
        ) {

            vencedor.textContent =
                "Eleição encerrada sem votos válidos.";

            return;

        }

        const maiorQuantidade = Math.max(
            ...candidatos.map(c => c.votos)
        );

        const vencedores = candidatos.filter(
            c => c.votos === maiorQuantidade
        );

        if (vencedores.length > 1) {

            vencedor.appendChild(
                criarElemento(
                    "h3", "", "Empate eleitoral"
                )
            );

            vencedores.forEach(candidato => {

                vencedor.appendChild(
                    criarElemento(
                        "p",
                        "",
                        candidato.nome + " — " +
                        candidato.votos + " votos"
                    )
                );

            });

            return;

        }

        const candidato = vencedores[0];

        vencedor.append(

            criarElemento(
                "h2", "verde", candidato.nome
            ),

            criarElemento(
                "p",
                "",
                "Número: " + candidato.numero +
                " | Partido: " + candidato.partido
            ),

            criarElemento(
                "p",
                "",
                candidato.votos + " votos válidos — " +
                formatarPercentual(candidato.percentual)
            )

        );

    }

    let atualizando = false;

    async function atualizarApuracao() {

        if (atualizando) {
            return;
        }

        atualizando = true;

        try {

            const resposta = await fetch(
                "/api/painel",
                { cache: "no-store" }
            );

            if (!resposta.ok) {
                throw new Error("Falha na consulta");
            }

            const dados = await resposta.json();

            atualizarIndicadores(dados.status);

            atualizarRanking(dados.ranking);

            atualizarResultado(
                dados.status,
                dados.ranking
            );

            elemento("conexao-apuracao").textContent =
                "Motor C conectado";

            elemento("conexao-apuracao").style.color =
                "#86efac";

            elemento("ultima-atualizacao").textContent =
                "Última atualização: " +
                new Date().toLocaleTimeString("pt-BR");

        } catch (erro) {

            elemento("conexao-apuracao").textContent =
                "Falha na conexão";

            elemento("conexao-apuracao").style.color =
                "#fca5a5";

            console.error(erro);

        } finally {

            atualizando = false;

        }

    }

    atualizarApuracao();

    setInterval(atualizarApuracao, 1000);

}
