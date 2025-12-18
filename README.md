# 📋 Simple CLI Kanban Board

> **Produtividade direto no terminal.** Um gerenciador de tarefas ágil desenvolvido em C, focado em performance e compatibilidade.

![Badge C](https://img.shields.io/badge/Language-C-00599C?style=flat-square&logo=c&logoColor=white)
![Badge Status](https://img.shields.io/badge/Status-Stable-success?style=flat-square)

## 📸 Preview
![Preview do Kanban](https://i.imgur.com/AD2pUhV.png)

---

## 💡 Sobre o Projeto
Este projeto nasceu da necessidade de aplicar conceitos básicos da linguagem **C** em uma ferramenta útil para o dia a dia.

Diferente de aplicativos complexos, o **Simple CLI Kanban** roda instantaneamente no terminal, consumindo recursos mínimos. O objetivo foi criar uma aplicação robusta que persiste dados e oferece uma interface visual limpa, mesmo em ambientes limitados (como o prompt de comando do Windows).

### Por que C?
Escolhi desenvolver em C para exercitar fundamentos essenciais da programação:
* **Gestão de Memória e Buffers:** Controle preciso de input/output.
* **Manipulação de Arquivos:** Persistência de dados (sem banco de dados externo).
* **Estruturas de Dados:** Uso de `Structs` e vetores para organização lógica.

## ✨ Funcionalidades
* **Quadro Visual:** Visualização clara das colunas `A FAZER`, `FAZENDO` e `CONCLUIDO`.
* **Persistência Automática:** As tarefas são salvas em `tarefas.txt` e carregadas automaticamente na próxima execução.
* **CRUD Completo:** Adicionar, Avançar Status e Remover tarefas.
* **UX Aprimorada:** Feedback visual com cores ANSI e tratamento de erros de digitação.
* **Compatibilidade:** Otimizado para rodar sem falhas no **Dev-C++** e terminais Windows/Linux.

## 🛠️ Tecnologias Utilizadas
* **Linguagem:** C (Standard ISO)
* **IDE:** Dev-C++ / VS Code
* **Conceitos:** File I/O, Structs, String Manipulation, ANSI Escape Codes.

## 🚀 Como Executar

### Opção 1: Via Dev-C++ (Windows)
1.  Abra o arquivo `.c` no Dev-C++.
2.  Pressione `F11` (Compile & Run).

### Opção 2: Via Terminal (GCC)
Se você tiver o GCC instalado:
```bash
# Compilar
gcc kanban.c -o kanban

# Executar
./kanban