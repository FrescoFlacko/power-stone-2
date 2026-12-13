/* @unit 0c2e1a74-0c2e1a98 @fill 00 */
typedef struct Node Node;
struct Node {
    int tag;
    Node *next;
    int value;
    int pad[2];
    int (*callback)(Node *);
};

int kmyi_driver_list_invoke_callbacks(Node *root)
{
    Node *node = root->next;
    if (node) {
        for (;;) {
            if (node->callback != 0) {
                (*node->callback)(node);
            }
            node = node->next;
            if (!node) break;
        }
    }
    return 0;
}
