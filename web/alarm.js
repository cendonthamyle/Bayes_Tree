function initializeAlarm() {
    const page = document.getElementById("alarm-sequence");
    const tree = page.querySelector(".tree");
    const pool = page.querySelector(".pool");
    const status = page.querySelector("output");
    const playButton = page.querySelector('[data-alarm="play"]');
    const nextButton = page.querySelector('[data-alarm="next"]');
    const resetButton = page.querySelector('[data-alarm="reset"]');
    const layoutSelect = page.querySelector("#alarm-layout");
    const fitButton = page.querySelector('[data-alarm="fit"]');
    const data = window.bayesTreeData;

    if (data == null ||
        data.version !== 1 ||
        Array.isArray(data.nodes) === false ||
        Array.isArray(data.edges) === false ||
        data.nodes.length !== 37 ||
        data.edges.length !== 36) {
        status.textContent = "Gere os dados do ALARM para exibir a árvore.";
        return;
    }

    const labels = new Map();
    const children = new Map();
    const positions = new Map();
    const steps = [{ parent: data.root, edges: [] }];
    const svgNamespace = "http://www.w3.org/2000/svg";
    const maximumWeight = Math.max(...data.edges.map((edge) => edge.weight));

    let leafCount = 0;
    let step = 0;
    let timer = null;
    let freeView = null;
    let hierarchy = null;
    let hierarchyZoom = 1;
    let drag = null;

    for (const node of data.nodes) {
        labels.set(node.id, node.label);
        children.set(node.id, []);
    }

    for (const edge of data.edges) {
        children.get(edge.from).push(edge);
    }

    function visit(nodeId, depth) {
        const branches = children.get(nodeId);
        const y = 38 + depth * 88;

        if (branches.length === 0) {
            positions.set(nodeId, { x: 72 + leafCount * 126, y: y });
            leafCount += 1;
            return;
        }

        steps.push({ parent: nodeId, edges: branches });

        for (const edge of branches) {
            visit(edge.to, depth + 1);
        }

        const left = positions.get(branches[0].to);
        const right = positions.get(branches[branches.length - 1].to);
        positions.set(nodeId, { x: (left.x + right.x) / 2, y: y });
    }

    function svgElement(tag, attributes) {
        const element = document.createElementNS(svgNamespace, tag);

        for (const [name, value] of Object.entries(attributes)) {
            element.setAttribute(name, value);
        }

        return element;
    }

    function branchPath(parent, child) {
        const start = parent.y + 13;
        const end = child.y - 14;
        const middle = (start + end) / 2;
        const offset = child.x - parent.x;

        if (offset === 0) {
            return `M ${parent.x} ${start} V ${end}`;
        }

        const direction = Math.sign(offset);
        const radius = Math.min(12, Math.abs(offset) / 2, (end - start) / 4);
        const exitX = parent.x + direction * radius;
        const entryX = child.x - direction * radius;

        return `M ${parent.x} ${start} ` +
            `V ${middle - radius} ` +
            `Q ${parent.x} ${middle} ${exitX} ${middle} ` +
            `H ${entryX} ` +
            `Q ${child.x} ${middle} ${child.x} ${middle + radius} ` +
            `V ${end}`;
    }

    function drawTree(visibleNodes, visibleEdges, current) {
        let height = 120;

        for (const nodeId of visibleNodes) {
            height = Math.max(height, positions.get(nodeId).y + 40);
        }

        const svg = svgElement("svg", {
            width: 20 + leafCount * 126,
            height: height,
            role: "img",
            "aria-label": `Árvore do ALARM com ${visibleEdges.length} arestas`
        });

        const definitions = svgElement("defs", {});
        const arrow = svgElement("marker", {
            id: "alarm-edge-arrow",
            viewBox: "0 0 8 8",
            refX: 7,
            refY: 4,
            markerWidth: 7,
            markerHeight: 7,
            markerUnits: "userSpaceOnUse",
            orient: "auto"
        });

        arrow.append(svgElement("path", {
            d: "M 0 0 L 8 4 L 0 8 Z",
            fill: "#d4a36f"
        }));
        definitions.append(arrow);
        svg.append(definitions);

        for (const edge of visibleEdges) {
            let width = 1;

            if (maximumWeight > 0) {
                width += 2.8 * edge.weight / maximumWeight;
            }

            const path = svgElement("path", {
                class: "branch",
                d: branchPath(positions.get(edge.from), positions.get(edge.to)),
                "stroke-width": width,
                "marker-end": "url(#alarm-edge-arrow)"
            });

            if (current.edges.includes(edge)) {
                path.classList.add("reveal");
            }

            const title = svgElement("title", {});
            title.textContent = `${labels.get(edge.from)} → ${labels.get(edge.to)} · ` +
                `${edge.weight.toFixed(6)} bits`;
            path.append(title);
            svg.append(path);
        }

        for (const nodeId of visibleNodes) {
            const { x, y } = positions.get(nodeId);
            const label = labels.get(nodeId);
            const width = Math.max(48, label.length * 7 + 15);
            const group = svgElement("g", { class: "vertex" });

            if (nodeId === data.root) {
                group.classList.add("root");
            }

            if (nodeId === current.parent) {
                group.classList.add("active");
            }

            if (current.edges.some((edge) => edge.to === nodeId)) {
                group.classList.add("reveal");
            }

            const box = svgElement("rect", {
                x: x - width / 2,
                y: y - 13,
                width: width,
                height: 26,
                rx: 6
            });

            const text = svgElement("text", { x: x, y: y });
            text.textContent = label;
            group.append(box, text);
            svg.append(group);
        }

        tree.replaceChildren(svg);

        const bounds = svg.getBBox();
        const padding = 22;
        hierarchy = {
            svg: svg,
            x: bounds.x - padding,
            y: bounds.y - padding,
            width: bounds.width + 2 * padding,
            height: bounds.height + 2 * padding
        };

        svg.setAttribute("viewBox",
            `${hierarchy.x} ${hierarchy.y} ${hierarchy.width} ${hierarchy.height}`);
        resizeHierarchy(hierarchyZoom);

        const focus = positions.get(current.parent);
        tree.scrollLeft =
            (focus.x - hierarchy.x) * hierarchyZoom - tree.clientWidth / 2;
        tree.scrollTop =
            (focus.y - hierarchy.y) * hierarchyZoom - tree.clientHeight / 2;
    }

    function resizeHierarchy(zoom) {
        hierarchyZoom = zoom;
        hierarchy.svg.setAttribute("width", hierarchy.width * zoom);
        hierarchy.svg.setAttribute("height", hierarchy.height * zoom);
    }

    function destroyFreeView() {
        if (freeView !== null) {
            freeView.network.destroy();
            freeView = null;
        }
    }

    function drawFreeTree(visibleNodes, visibleEdges) {
        if (freeView === null) {
            const container = document.createElement("div");
            container.className = "tree-host";
            tree.replaceChildren(container);

            const nodes = new window.vis.DataSet();
            const edges = new window.vis.DataSet();
            const network = new window.vis.Network(container, { nodes, edges }, {
                layout: { hierarchical: false },
                physics: {
                    enabled: true,
                    solver: "barnesHut"
                },
                interaction: {
                    dragNodes: true,
                    dragView: true,
                    zoomView: true
                },
                nodes: {
                    shape: "box",
                    color: {
                        background: "#163036",
                        border: "#c88956"
                    },
                    font: { color: "#f9e5c7" }
                },
                edges: {
                    arrows: "to",
                    color: "#d4a36f",
                    smooth: false
                }
            });

            freeView = { network, nodes, edges };
        }

        const newNodes = [];
        for (const id of visibleNodes) {
            if (freeView.nodes.get(id) === null) {
                newNodes.push({ id, label: labels.get(id) });
            }
        }

        const newEdges = [];
        for (const edge of visibleEdges) {
            // Each child has exactly one incoming edge.
            const id = edge.to;

            if (freeView.edges.get(id) === null) {
                let width = 1;

                if (maximumWeight > 0) {
                    width += 2.8 * edge.weight / maximumWeight;
                }

                newEdges.push({
                    id: id,
                    from: edge.from,
                    to: edge.to,
                    width: width,
                    title: `${edge.weight.toFixed(6)} bits`
                });
            }
        }

        if (newNodes.length > 0) {
            freeView.nodes.add(newNodes);
        }

        if (newEdges.length > 0) {
            freeView.edges.add(newEdges);
        }
    }

    function fitNetwork() {
        if (freeView !== null) {
            freeView.network.fit();
            return;
        }

        if (hierarchy === null) {
            return;
        }

        const zoom = Math.min(
            tree.clientWidth / hierarchy.width,
            tree.clientHeight / hierarchy.height,
            1
        );

        if (zoom > 0) {
            resizeHierarchy(zoom);
            tree.scrollLeft = 0;
            tree.scrollTop = 0;
        }
    }

    function render() {
        const visibleNodes = new Set();
        const visibleEdges = [];

        if (step > 0) {
            visibleNodes.add(data.root);
        }

        for (const item of steps.slice(0, step)) {
            for (const edge of item.edges) {
                visibleEdges.push(edge);
                visibleNodes.add(edge.to);
            }
        }

        const pending = [];

        for (const node of data.nodes) {
            if (node.id === data.root || visibleNodes.has(node.id)) {
                continue;
            }

            const chip = document.createElement("span");
            chip.textContent = node.label;
            pending.push(chip);
        }

        pool.replaceChildren(...pending);
        pool.hidden = pending.length === 0;
        pool.classList.toggle("compact", step > 0);
        tree.hidden = step === 0;
        tree.dataset.layout = layoutSelect.value;
        layoutSelect.disabled = step === 0 ||
            typeof window.vis?.Network !== "function";
        fitButton.disabled = step === 0;

        const finished = step === steps.length;
        playButton.disabled = finished;
        nextButton.disabled = finished;
        resetButton.disabled = step === 0 && timer === null;

        playButton.textContent = "Reproduzir";
        if (timer !== null) {
            playButton.textContent = "Pausar";
        }

        if (step === 0) {
            status.textContent = `${pending.length} variáveis soltas`;
            destroyFreeView();
            hierarchy = null;
            hierarchyZoom = 1;
            tree.replaceChildren();
            return;
        }

        const current = steps[step - 1];

        if (step === 1) {
            status.textContent = `Raiz: ${labels.get(data.root)}`;
        } else if (finished) {
            status.textContent = `${visibleNodes.size} nós · ${visibleEdges.length} arestas`;
        } else {
            status.textContent = `${labels.get(current.parent)} · ` +
                `${visibleEdges.length} / ${data.edges.length} arestas`;
        }

        if (layoutSelect.value === "free") {
            hierarchy = null;
            drawFreeTree(visibleNodes, visibleEdges);
        } else {
            destroyFreeView();
            drawTree(visibleNodes, visibleEdges, current);
        }
    }

    function stop() {
        clearInterval(timer);
        timer = null;
    }

    function advance() {
        if (step < steps.length) {
            step += 1;
        }

        if (step === steps.length) {
            stop();
        }

        render();
    }

    tree.addEventListener("wheel", (event) => {
        if (hierarchy === null) {
            return;
        }

        event.preventDefault();

        const viewport = tree.getBoundingClientRect();
        const pointerX = event.clientX - viewport.left;
        const pointerY = event.clientY - viewport.top;
        const drawingX = (tree.scrollLeft + pointerX) / hierarchyZoom;
        const drawingY = (tree.scrollTop + pointerY) / hierarchyZoom;
        const zoom = hierarchyZoom * Math.exp(-event.deltaY * 0.002);
        const minimumZoom = Math.min(
            0.2,
            tree.clientWidth / hierarchy.width,
            tree.clientHeight / hierarchy.height
        );

        resizeHierarchy(Math.max(minimumZoom, Math.min(zoom, 3)));
        tree.scrollLeft = drawingX * hierarchyZoom - pointerX;
        tree.scrollTop = drawingY * hierarchyZoom - pointerY;
    }, { passive: false });

    tree.addEventListener("pointerdown", (event) => {
        if (hierarchy === null || event.button !== 0 ||
            event.pointerType === "touch" || event.target === tree) {
            return;
        }

        drag = {
            id: event.pointerId,
            x: event.clientX,
            y: event.clientY,
            left: tree.scrollLeft,
            top: tree.scrollTop
        };
        tree.setPointerCapture(event.pointerId);
    });

    tree.addEventListener("pointermove", (event) => {
        if (drag === null || event.pointerId !== drag.id) {
            return;
        }

        tree.scrollLeft = drag.left - (event.clientX - drag.x);
        tree.scrollTop = drag.top - (event.clientY - drag.y);
    });

    tree.addEventListener("lostpointercapture", () => {
        drag = null;
    });

    visit(data.root, 0);

    layoutSelect.addEventListener("change", () => {
        render();
        fitNetwork();
    });

    fitButton.addEventListener("click", fitNetwork);

    playButton.addEventListener("click", () => {
        if (timer !== null) {
            stop();
            render();
            return;
        }

        timer = setInterval(advance, 900);
        advance();
    });

    nextButton.addEventListener("click", () => {
        stop();
        advance();
    });

    resetButton.addEventListener("click", () => {
        stop();
        step = 0;
        render();
    });

    render();
}

initializeAlarm();