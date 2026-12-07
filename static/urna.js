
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
