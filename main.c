#include <stdio.h>
#include <stdlib.h>
#include "cJSON.h"

#define curPATH "./data/default/currencies.json"

char curInput[4] = "GSC" ;
float amount = 0;
char curOutput[4] = "GSC";

char *read_file(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) return NULL;

    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    rewind(f);

    char *data = (char*)malloc(len + 1);
    if (!data) {
        fclose(f);
        return NULL;
    }

    fread(data, 1, len, f);
    data[len] = '\0';
    fclose(f);
    return data;
}

int main() {
    char *cur_json_str = read_file(curPATH);
    if (!cur_json_str) {
        printf("Could not open data from %s: ", curPATH);
        return 1;
    }

    cJSON *root = cJSON_Parse(cur_json_str);
    free(cur_json_str);

    if (!root) {
        printf("Error parsing JSON");
        return 1;
    }

    cJSON *currency = NULL;
    cJSON_ArrayForEach(currency, root) {
        const char *code = currency->string;
        cJSON *name_item = cJSON_GetObjectItem(currency, "name");
        cJSON *value_item = cJSON_GetObjectItem(currency, "value");

        if (cJSON_IsString(name_item) && cJSON_IsNumber(value_item)) {
            printf("%s: %s (%.2f)\n",
                   code,
                   name_item->valuestring,
                   value_item->valuedouble);
        }
    }

    char *string = cJSON_Print(root);

    int running = 1;
    while (running == 1)
    {
        printf("Convert (cur input, amount, cur output):");
        scanf("%s %d %s", curInput, amount, curOutput);

        printf("Conversion of %f %s to %s", amount, curInput, curOutput);
    }

    cJSON_Delete(root);
    return 0;
}