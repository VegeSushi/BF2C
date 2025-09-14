#include <stdio.h>
#include <stdlib.h>

void write_indent(int amount, FILE *file) {
    for (int i = 0; i < amount; i++) {
        fputc('\t', file);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input> <output>\n", argv[0]);
        return 1;
    }

    FILE *bf = fopen(argv[1], "r");
    FILE *c = fopen(argv[2], "w");

    int indent = 0;

    fprintf(c, "#include <stdio.h>\n");
    fprintf(c, "int main() {\n");
    indent++;
    fprintf(c, "\tunsigned char tape[30000] = {0};\n");
    fprintf(c, "\tunsigned char *ptr = tape;\n");

    int ch;
    while ((ch = fgetc(bf)) != EOF) {
        if (ch == '>') {
            write_indent(indent, c);
            fprintf(c, "ptr++;\n");
        } else if (ch == '<') {
            write_indent(indent, c);
            fprintf(c, "ptr--;\n");
        } else if (ch == '+') {
            write_indent(indent, c);
            fprintf(c, "(*ptr)++;\n");
        } else if (ch == '-') {
            write_indent(indent, c);
            fprintf(c, "(*ptr)--;\n");
        } else if (ch == '.') {
            write_indent(indent, c);
            fprintf(c, "putchar(*ptr);\n");
        } else if (ch == ',') {
            write_indent(indent, c);
            fprintf(c, "*ptr = getchar();\n");
        } else if (ch == '[') {
            write_indent(indent, c);
            fprintf(c, "while (*ptr) {\n");
            indent++;
        } else if (ch == ']') {
            indent--;
            write_indent(indent, c);
            fprintf(c, "}\n");
        }
    }

    write_indent(indent, c);
    fprintf(c, "return 0;\n");
    indent--;
    write_indent(indent, c);
    fprintf(c, "}\n");

    fclose(bf);
    fclose(c);

    return 0;
}
