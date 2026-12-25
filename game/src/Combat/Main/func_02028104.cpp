#include <globaldefs.h>
extern "C" void RunNodeGraphScript_02028048(int, int, struct Struct_02013fb4*, int);

struct Struct_02028104;
extern "C" void func_0202811c(struct Struct_02028104* arg0);

// USA: LoadNodeGraph_02028104
extern "C" ARM void LoadNodeGraph_02028104(struct Struct_02028104* graph, int allocator, int code, int length) {
    RunNodeGraphScript_02028048((int)(graph), (int)(allocator), (struct Struct_02013fb4*)(code), (int)(length));
    func_0202811c(graph);
}
