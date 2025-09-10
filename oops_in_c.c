/* oops_in_c.c */
#include "oops_in_c.h"

// Utility Functions
void zero(int8 *str, int16 size) {
    int8 *p;
    int16 n;

    for (n=0, p=str; n<size; n++, p++)
        *p = 0;

    return;
}

void stringcopy(int8 * str1, int8 * str2){
    int8 * p;
    int8 * q;
    for(p = str1, q = str2; *p != '\0'; p++, q++){
        *q = *p;
    }
    *q = '\0';
}

size_t stringlen(int8 * str){
    size_t count;
    int8 * p;
    for(p = str, count = 0; *p!='\0'; count++, p++);
    return count;
}

String * concat_(String * input){
    int16 size;
    int16 len;
    int8 * p;
    String * this;

    this = (String*)_this;

    len = this->length + input->length;
    size = len + sizeof(String);

    this = (String*)realloc(this, $i size);
    assert(this);

    p = this->data + this->length;
    memcpy($c p, $c input->data, $i input->length);
    p = this->data + len;
    *p = '\0';
    this->length = len;

    return this;
}

int8 * input(void) {
    int8 buffer[1024];
    printf("Enter a string: ");
    if(fgets(buffer, sizeof(buffer), stdin) == NULL){
        return NULL;
    }

    size_t len = stringlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
        len--;
    }

    int8 * str = malloc(len + 1);
    assert(str);

    stringcopy(buffer, str);
    return str;
}

// Parent Functions
String * mkstring(int8 * str){
    int16 size;
    int16 len;
    String * p;

    assert(str);
    len = $2 stringlen((int8*) str);
    assert(len);

    size = len + sizeof(String) + 1;
    p = (String *) malloc($i size);
    assert(p);

    zero($1 p, size);
    memcpy($c p->data, $c str, $i len);
    p->length = len;
    p->concat = &concat_;
    return p;
}

void printstr(String * s){
    assert(s && s->length);
    printf("data = %s, length = %d\n", s->data, s->length);
}


// Child Functions
StringChild * mkstring_child(String * parent, int8 * child_data) {
    int8 len;
    assert(parent && child_data);

    len = stringlen(child_data);
    StringChild * child = (StringChild*)malloc(sizeof(StringChild)+len+1);
    assert(child);

    child->parent = parent;  // link to parent
    child->length = len;  // track child’s own data length
    memcpy(child->data, child_data, len);
    child->data[len] = '\0';  // null-terminate
    return child;
}

void printstr_child(StringChild *child) {
    assert(child && child->parent);
    printf("Child parent data = %s, parent length = %d\n", child->parent->data, child->parent->length);
    printf("Child data = %s, child length = %d\n",  child->data, child->length);
}

int main(int argc, char *argv[]) {
    String * s1 = mkstring(input());
    String * s2 = mkstring(input());

    printstr(s1);
    printstr(s2);

    s1 = $(s1)->concat(s2);
    printstr(s1);

    StringChild *child = mkstring_child(s1, (int8*)"Child");
    printstr_child(child);

    s1 = $(s1)->concat(mkstring((int8*)"Adding new data to parent"));
    child->parent = s1;

    printstr_child(child);

    return 0;
}