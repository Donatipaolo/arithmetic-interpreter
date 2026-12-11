
type node = {
    v: number | string;
    childs: node[];
};

type PositionedNode = {
    value: string;
    x: number;
    y: number;
    childs: PositionedNode[];
};

export function leftRighePrintTree(root: node): void {

    console.log(root.v);

    function printChildren(n: node, prefix: string): void {
        n.childs.forEach((child, index) => {
            const isLast = index === n.childs.length - 1;

            console.log(
                prefix + (isLast ? "└── " : "├── ") + child.v
            );

            printChildren(
                child,
                prefix + (isLast ? "    " : "│   ")
            );
        });
    }

    printChildren(root, "");
}

export function topDownPrintTree(root: node): void {
    const nodeGap = 4;
    const levelGap = 2;

    // Calcola la larghezza minima del sottoalbero
    function measure(n: node): number {
        const labelWidth = String(n.v).length;

        if (n.childs.length === 0)
            return labelWidth;

        const childrenWidth = n.childs.reduce(
            (sum, child) => sum + measure(child),
            0
        ) + nodeGap * (n.childs.length - 1);

        return Math.max(labelWidth, childrenWidth);
    }

    // Posiziona ricorsivamente i nodi
    function layout(n: node, left: number, y: number): PositionedNode {
        const width = measure(n);
        const value = String(n.v);

        const childrenWidth = n.childs.reduce(
            (sum, child) => sum + measure(child),
            0
        ) + nodeGap * Math.max(0, n.childs.length - 1);

        let childLeft = left + Math.floor((width - childrenWidth) / 2);

        const childs: PositionedNode[] = n.childs.map(child => {
            const childWidth = measure(child);
            const positioned = layout(
                child,
                childLeft,
                y + levelGap + 1
            );

            childLeft += childWidth + nodeGap;
            return positioned;
        });

        const center = left + Math.floor(width / 2);

        return {
            value,
            x: center,
            y,
            childs
        };
    }

    const tree = layout(root, 0, 0);

    // Trova dimensioni della matrice
    function getBounds(n: PositionedNode): number {
        return Math.max(
            n.x + Math.ceil(n.value.length / 2),
            ...n.childs.map(getBounds)
        );
    }

    function getMaxY(n: PositionedNode): number {
        return Math.max(n.y, ...n.childs.map(getMaxY));
    }

    const rows = getMaxY(tree) + 1;
    const cols = getBounds(tree) + 2;

    const canvas: string[][] = Array.from(
        { length: rows },
        () => Array(cols).fill(" ")
    );

    function put(x: number, y: number, char: string): void {
        if (y >= 0 && y < rows && x >= 0 && x < cols)
            canvas[y][x] = char;
    }

    // Disegna nodi e collegamenti
    function draw(n: PositionedNode): void {
        const start = n.x - Math.floor(n.value.length / 2);

        for (let i = 0; i < n.value.length; i++)
            put(start + i, n.y, n.value[i]);

        if (n.childs.length > 0) {
            const childY = n.childs[0].y;
            const connectorY = n.y + 1;

            const childCenters = n.childs.map(c => c.x);

            const minX = Math.min(n.x, ...childCenters);
            const maxX = Math.max(n.x, ...childCenters);

            // Linea orizzontale
            for (let x = minX; x <= maxX; x++)
                put(x, connectorY, "─");

            // Collegamenti verticali
            put(n.x, connectorY, "┬");

            for (const child of n.childs) {
                put(child.x, childY - 1, "┴");

                for (let y = connectorY + 1; y < childY - 1; y++)
                    put(child.x, y, "│");
            }

            // Giunzioni
            if (n.childs.length > 1) {
                put(minX, connectorY, "├");
                put(maxX, connectorY, "┤");
            }

            for (const child of n.childs)
                draw(child);
        }
    }

    draw(tree);

    console.log(
        canvas.map(row => row.join("").trimEnd()).join("\n")
    );
}
