# Campo Minado em C

Implementação clássica do jogo **Campo Minado** para terminal, escrita em linguagem C com alocação dinâmica de memória, cores via códigos ANSI, cronômetro de partida e ranking salvo em arquivo binário.

## Funcionalidades

- **Menu interativo** com letreiro em ASCII (`Jogar`, `Como Jogar`, `Rank` e `Sair`).
- **Três níveis de dificuldade:**
  - **Fácil:** 8 linhas × 10 colunas — 10 bombas
  - **Médio:** 14 linhas × 18 colunas — 40 bombas
  - **Difícil:** 20 linhas × 24 colunas — 99 bombas
- **Tabuleiro dinâmico:** matriz de `struct Celula` alocada e liberada dinamicamente (`malloc` / `free`).
- **Expansão automática:** ao abrir uma célula sem bombas ao redor (`0`), todas as células adjacentes válidas são reveladas em cascata.
- **Sistema de bandeiras:** permite marcar e desmarcar suspeitas de bomba.
- **Cronômetro integrado:** inicia na primeira abertura de célula e exibe o tempo em minutos e segundos (`X min e Y s`).
- **Ranking Top 5 por dificuldade:** armazena os 5 menores tempos de cada modo em `tempos.bin`.

## Como jogar

1. No menu inicial, escolha uma opção:
   - `1` para jogar
   - `2` para ver as regras
   - `3` para consultar o ranking
   - `4` para sair
2. Escolha a dificuldade (`1`, `2`, `3` ou `4` para voltar).
3. A cada jogada, informe:
   - O índice da **linha** (começando em `0`)
   - O índice da **coluna** (começando em `0`)
   - A ação: `0` para **abrir** ou `1` para **colocar/retirar bandeira**
4. Você vence ao abrir todas as células sem bomba (sem bandeiras nelas). Abrir uma célula com bomba encerra a partida.

## Como compilar e executar

### Pré-requisitos
- Compilador C (**GCC / MinGW** no Windows ou **GCC** no Linux/macOS).
- Terminal com suporte a cores ANSI (PowerShell moderno, Windows Terminal ou terminal integrado do VS Code).

### Passo a passo

```bash
# Clone o repositório
git clone [https://github.com/SEU-USUARIO/campo-minado-c.git](https://github.com/SEU-USUARIO/campo-minado-c.git)
cd campo-minado-c
```

No **Windows (PowerShell)**:
```powershell
gcc -Wall -Wextra campo_minado.c -o campo_minado.exe
./campo_minado.exe
```

No **Linux / macOS**:
```bash
gcc -Wall -Wextra campo_minado.c -o campo_minado
./campo_minado
```

## Estrutura do projeto

```text
campo-minado-c/
├── campo_minado.c   # Código-fonte do jogo
├── .gitignore       # Ignora executáveis, tempos.bin e arquivos .env
└── README.md        # Documentação do projeto
```

## Autores

- **Ferdinando Felix da Silva Segundo**
- **Sayan Bruno da Silva Soares**