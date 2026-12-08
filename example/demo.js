"use strict";

const dados = window.dadosKruskal;
if (dados && window.vis) {
    const avancar = document.getElementById("avancar");
    const voltar = document.getElementById("voltar");
    const estado = document.getElementById("estado");
    const historico = document.getElementById("historico");
    const nos = Array.from({ length: dados.vertices }, (_, indice) => {
        const letra = String.fromCharCode(65 + indice);
        return { id: letra, label: letra };
    });

    const arestas = new vis.DataSet();
    new vis.Network(document.getElementById("grafo"), { nodes: nos, edges: arestas }, {
        layout: { randomSeed: 42 },
        edges: { smooth: false }
    });

    let passo = 0;
    function atualizar() {
        const examinadas = dados.passos.slice(0, passo);
        arestas.clear();
        examinadas.forEach((aresta, indice) => {
            if (aresta.aceita || indice === passo - 1) {
                arestas.add({
                    from: aresta.origem,
                    to: aresta.destino,
                    label: String(aresta.peso),
                    dashes: !aresta.aceita,
                    color: aresta.aceita ? "#075985" : "#a51818"
                });
            }
        });

        historico.replaceChildren(...examinadas.map(aresta => {
            const item = document.createElement("li");
            const decisao = aresta.aceita ? "aceita" : "rejeitada por formar ciclo";
            item.textContent = `${aresta.origem}–${aresta.destino} (peso ${aresta.peso}) — ${decisao}`;
            if (!aresta.aceita) item.className = "rejeitada";
            return item;
        }));

        avancar.disabled = passo === dados.passos.length;
        voltar.disabled = passo === 0;
        const peso = examinadas.reduce((soma, aresta) => soma + (aresta.aceita ? aresta.peso : 0), 0);
        estado.textContent = `Passo ${passo} de ${dados.passos.length} · Peso acumulado ${peso}`;
        if (avancar.disabled) {
            estado.textContent += dados.conectada ? " · Árvore concluída" : " · Floresta concluída";
        }
    }

    avancar.onclick = () => { passo++; atualizar(); };
    voltar.onclick = () => { passo--; atualizar(); };
    atualizar();
}
