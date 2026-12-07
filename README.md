# Sistema de Votação e Apuração em Tempo Real

Projeto acadêmico desenvolvido para a disciplina de
Estruturas de Dados do curso de Engenharia de Software
do Instituto Brasileiro de Ensino, Desenvolvimento e
Pesquisa (IDP).

## 1. Sobre o projeto

O sistema simula o funcionamento de uma seção eleitoral,
permitindo o cadastro de eleitores e candidatos, o
gerenciamento das filas de atendimento, o registro de
votos e a apuração dos resultados em tempo real.

A lógica eleitoral e as estruturas de dados foram
implementadas em linguagem C, enquanto a interface web
foi desenvolvida utilizando Python, Flask, HTML, CSS
e JavaScript.

## 2. Objetivos

- Aplicar estruturas de dados em um problema prático.
- Implementar filas comuns e filas de prioridade.
- Utilizar listas encadeadas para organizar o ranking.
- Integrar a linguagem C com uma aplicação web.
- Garantir o cumprimento das regras da votação.
- Apresentar os resultados eleitorais em tempo real.

## 3. Funcionalidades

### Painel do mesário

- Cadastro de eleitores.
- Cadastro de candidatos.
- Classificação de prioridades.
- Gerenciamento das filas de atendimento.
- Início e encerramento da eleição.
- Autorização da votação.
- Monitoramento da cabine eleitoral.

### Urna eletrônica

- Teclado numérico.
- Identificação do candidato.
- Confirmação e correção do voto.
- Registro de votos válidos, brancos e nulos.
- Bloqueio da votação sem autorização do mesário.

### Apuração

- Atualização automática dos resultados.
- Total de eleitores cadastrados.
- Total de votos registrados.
- Percentual de participação eleitoral.
- Contagem de votos válidos, brancos e nulos.
- Ranking dos candidatos.
- Barras representando os percentuais de votação.
- Identificação do vencedor após o encerramento.
- Tratamento de empates e ausência de votos válidos.

## 4. Estruturas de dados

### Fila comum

Utiliza o princípio FIFO (First In, First Out).

O primeiro eleitor que entra na fila comum é o
primeiro a ser atendido dentro dessa fila.

### Fila de prioridade

Organiza os eleitores conforme o nível de prioridade
definido pelas regras do sistema.

Níveis utilizados:

- 0: prioridade comum.
- 1: prioridade preferencial.
- 2: prioridade especial.

### Lista encadeada

Utilizada na organização dos candidatos e na atualização
do ranking eleitoral de acordo com os votos recebidos.

## 5. Regras da eleição

O sistema possui três estados:

| Estado | Valor | Descrição |
|---|---|---|
| PREPARACAO | 0 | Eleição aguardando início |
| EM_ANDAMENTO | 1 | Eleição em andamento |
| ENCERRADA | 2 | Eleição encerrada |

O registro de votos depende da autorização do mesário
e do estado da eleição.

O percentual de cada candidato é calculado considerando
apenas os votos válidos.

## 6. Tecnologias utilizadas

- C
- Python
- Flask
- ctypes
- HTML5
- CSS3
- JavaScript
- GCC
- Makefile
- Git e GitHub

## 7. Estrutura do projeto

```text
sistema-votacao/
├── static/
│   ├── script.js
│   └── style.css
├── templates/
│   └── index.html
├── .gitignore
├── app.py
├── main.c
├── Makefile
├── README.md
├── requirements.txt
├── testes.c
├── votacao.c
└── votacao.h
```

### Responsabilidade dos arquivos

| Arquivo | Responsabilidade |
|---|---|
| votacao.c | Implementação das estruturas de dados e regras eleitorais |
| votacao.h | Declarações, estruturas, constantes e funções |
| main.c | Interface de execução em terminal |
| testes.c | Testes automatizados do sistema |
| app.py | Servidor Flask e integração entre Python e C |
| index.html | Interfaces do mesário, urna e apuração |
| style.css | Estilização das interfaces |
| script.js | Interatividade e comunicação com as APIs |
| Makefile | Automação da compilação e execução |
| requirements.txt | Dependências Python |
| .gitignore | Exclusão de arquivos desnecessários do versionamento |

## 8. Arquitetura do sistema

```text
Interface web
     |
HTML + CSS + JavaScript
     |
API Flask (Python)
     |
Biblioteca compartilhada (ctypes)
     |
Motor eleitoral em C
     |
Filas + Filas de prioridade + Listas encadeadas
```

A interface web realiza requisições ao servidor Flask.

O Python utiliza ctypes para acessar as funções
implementadas em C por meio da biblioteca compartilhada.

As regras eleitorais e as estruturas de dados são
processadas pelo motor em C.

## 9. Como executar

### Requisitos

- GCC
- Make
- Python 3
- Git

### Criar o ambiente virtual

```bash
python3 -m venv .venv
source .venv/bin/activate
```

### Instalar as dependências

```bash
pip install -r requirements.txt
```

### Executar a aplicação web

```bash
make web
```

Acesse:

http://localhost:5000

No GitHub Codespaces, abra a porta 5000 pelo
encaminhamento de portas.

### Executar a versão em terminal

```bash
make run
```

### Executar os testes automatizados

```bash
make test
```

### Limpar os arquivos gerados pela compilação

```bash
make clean
```

## 10. Rotas da aplicação

| Rota | Funcionalidade |
|---|---|
| / | Painel do mesário |
| /urna | Urna eletrônica |
| /apuracao | Apuração dos votos |

## 11. API

| Método | Endpoint | Funcionalidade |
|---|---|---|
| GET | /api/status | Consultar situação da eleição |
| GET | /api/ranking | Consultar ranking |
| GET | /api/painel | Consultar status e ranking |
| POST | /api/candidatos | Cadastrar candidato |
| POST | /api/eleitores | Cadastrar eleitor |
| POST | /api/iniciar | Iniciar eleição |
| POST | /api/chamar | Chamar próximo eleitor |
| POST | /api/votar | Registrar voto |
| POST | /api/encerrar | Encerrar eleição |

## 12. Testes e validação

Foram realizados testes automatizados para verificar:

- Ordem FIFO da fila comum.
- Ordenação da fila de prioridade.
- Atualização do ranking na lista encadeada.
- Classificação das prioridades.
- Eleição completa e regras de votação.

Os testes utilizam AddressSanitizer e
UndefinedBehaviorSanitizer para auxiliar na
identificação de problemas de memória e comportamento
indefinido.

Todos os cinco testes automatizados foram aprovados.

Também foi realizada uma simulação eleitoral pela
interface web.

## 13. Considerações finais

O projeto demonstra a aplicação prática de estruturas
de dados em um sistema integrado, combinando o
processamento em linguagem C com uma interface web
interativa.

Trata-se de uma simulação desenvolvida exclusivamente
para fins acadêmicos, sem finalidade de utilização
em eleições oficiais.
