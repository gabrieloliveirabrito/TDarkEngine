---
name: Create Pull Request
description: Cria uma branch de feature, fix ou docs com os arquivos alterados e abre um pull request detalhado com destino à branch development. Use sempre que o usuário pedir para criar ou abrir um PR/pull request.
---

# Criar Pull Request

## Regras obrigatórias

- Execute este fluxo **somente** quando o usuário pedir explicitamente para criar/abrir um PR ou pull request.
- O PR deve ter **sempre** `development` como branch base (`--base development`).
- **Nunca** faça checkout, commit, push, merge ou qualquer alteração em `main`, em `development` ou em outra branch existente sem pedido explícito do usuário.
- Trabalhe somente em uma branch nova, criada a partir da branch atual, com um dos prefixos: `feat/`, `fix/` ou `docs/`.
- Nunca use `git push --force`, nunca descarte alterações locais (`git reset --hard`, `git clean -fd`, `git checkout -- .`) e nunca faça stash sem autorização.
- Se a branch atual não for `development`, pare e pergunte ao usuário antes de criar a branch, para não usar uma branch errada sem permissão.
- Se houver dúvida sobre quais alterações pertencem ao PR, liste os arquivos e pergunte antes de commitar.

## 1. Inspecionar o estado atual

```bash
git branch --show-current
git status --short --untracked-files=all
git diff --stat
git diff --name-only
```

Confirme que a branch atual é `development`. Verifique também se há arquivos gerados/artefatos de build, segredos ou alterações que não pertencem ao trabalho; não os inclua.

## 2. Escolher o tipo e o nome da branch

Classifique o conjunto de alterações:

- `docs/<slug>`: somente documentação (`*.md`, `docs/`, `SPECS/`, README ou documentação equivalente), sem mudança funcional em código.
- `fix/<slug>`: correção de bug, regressão ou comportamento incorreto, sem nova funcionalidade relevante.
- `feat/<slug>`: nova funcionalidade ou qualquer combinação que inclua feature (use `feat` quando houver feature + fix).

Regras do `<slug>`:

- Minúsculo, ASCII, kebab-case, curto e descritivo (2 a 5 palavras, no máximo ~50 caracteres).
- Derivado do objetivo principal do PR, sem acentos, espaços ou caracteres especiais.
- Verifique se já existe branch local ou remota:

```bash
git branch --list "<branch>"
git ls-remote --heads origin "<branch>"
```

Se já existir, use um sufixo único (por exemplo `-2`) ou pergunte ao usuário.

Crie a branch nova sem trocar para `main` ou para outra branch existente:

```bash
git switch -c "<branch>"
```

## 3. Revisar e commitar os arquivos alterados

Revise novamente os arquivos que serão incluídos:

```bash
git status --short --untracked-files=all
git diff --stat
```

Inclua os arquivos alterados que fazem parte do trabalho (inclusive arquivos novos, como documentação, testes e a própria skill quando for o caso) e crie o commit:

```bash
git add <arquivos-alterados>
git diff --cached --stat
git commit -m "<tipo>: <resumo curto>" -m "<corpo opcional com os pontos principais>"
```

Use mensagem de commit convencional alinhada ao prefixo escolhido (`feat:`, `fix:` ou `docs:`). Não faça commit diretamente em `development`, `main` ou outra branch existente.

## 4. Enviar a branch

Envie somente a branch nova:

```bash
git push -u origin "<branch>"
```

Nunca faça push para `main` ou `development` nesse fluxo.

## 5. Abrir o PR para development

Antes de criar, confirme que `development` existe no remoto e que o PR será aberto contra ela:

```bash
git ls-remote --heads origin development
```

Monte um corpo detalhado em um arquivo temporário (por exemplo em `/tmp/opencode/pr-body.md`) contendo:

- **Resumo** do objetivo do PR.
- **Alterações principais** agrupadas por área (Core, Engine, renderização, build, documentação, testes etc.).
- **Como foi validado** com os comandos e testes realmente executados.
- **Observações/riscos** relevantes, se houver.

Crie o PR com `gh`:

```bash
gh pr create \
  --base development \
  --head "<branch>" \
  --title "<tipo>: <título descritivo>" \
  --body-file /tmp/opencode/pr-body.md
```

Se o `gh` não estiver disponível ou autenticado, informe o erro e não tente contornar usando `main` ou outra branch como base.

## 6. Resposta final

Informe ao usuário:

- Tipo e nome da branch criada.
- Hash/resumo do commit.
- URL do PR aberto.
- Que o destino do PR é `development` e que `main`/outras branches não foram alteradas.
