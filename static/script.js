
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
