#include "network_export.h"

static void write_js_string(FILE *output, const char *text)
{
    fputc('"', output);

    for (const unsigned char *character = (const unsigned char *)text;
         *character;
         ++character){
        if (*character == '"' || *character == '\\'){
            fputc('\\', output);
            fputc(*character, output);
        } else if (*character < 0x20){
            fprintf(output, "\\u%04x", (unsigned int)*character);
        } else{
            fputc(*character, output);
        }
    }

    fputc('"', output);
}

int export_network_js(
    const Dictionary *dictionary,
    const ChowLiuDirectedTree *directed
){
    const char *output_path = "web/dados_rede.js";
    const char *temporary_path = "web/dados_rede.js.tmp";

    FILE *output = fopen(temporary_path, "wx");
    if (output == NULL){
        perror(temporary_path);
        return 0;
    }

    fprintf(output, "window.bayesTreeData = {\n");
    fprintf(output, "  version: 1,\n");
    fprintf(output, "  root: %zu,\n", directed->root);
    fprintf(output, "  nodes: [\n");

    for (size_t node = 0; node < dictionary->variable_count; ++node){
        if (node > 0){fputs(",\n", output);}

        fprintf(output, "    { id: %zu, label: ", node);
        write_js_string(output, dictionary->variables[node].name);
        fputs(" }", output);
    }

    fputs("\n  ],\n  edges: [\n", output);

    for (size_t index = 0; index < directed->edge_count; ++index){
        const ChowLiuEdge *edge = &directed->edges[index];

        if (index > 0) {fputs(",\n", output);}

        fprintf(output, "    { from: %zu, to: %zu, weight: %.17g }",
            edge->parent, edge->child, edge->weight);
    }

    fputs("\n  ]\n};\n", output);

    int write_failed = ferror(output);
    int close_result = fclose(output);

    if (write_failed || close_result == EOF){
        fprintf(stderr, "Could not write %s\n", temporary_path);
        remove(temporary_path);
        return 0;
    }

    if (rename(temporary_path, output_path) != 0){
        perror(output_path);
        remove(temporary_path);
        return 0;
    }

    return 1;
}