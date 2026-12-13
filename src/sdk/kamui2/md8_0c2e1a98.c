/* @unit 0c2e1a98-0c2e1b38 @fill 00 @poolalign 32 */
typedef struct Node Node;
struct Node {
    int tag;
    Node *next;
    int value;
    int (*callback)(Node *);
};

int kmyi_driver_list_contains_node(Node *root, Node *wanted, int value) {
    int found = 0;
    int one = 1;
    root = root->next;
    if (root) {
        do
        {
            if (((root == wanted) && root) && (root->value == value))
                found = one;
            root = root->next;
        }
        while (root);
    }
    return found;
}

int kmyi_driver_list_insert_node(Node *root, Node *entry, int value) {
    int status;
    if (kmyi_driver_list_contains_node(root, entry, value) == 0) {
        Node *next;
        entry->tag = (int) root;
        next = root->next;
        root->next = entry;
        entry->next = next;
        entry->value = value;
        if (entry->callback != 0)
            entry->callback(entry);
        status = 0;
    }
    else
    {
        status = 0xeeee;
    }
    return status;
}

extern int sdk_driver_scan_status_list(void *);
extern int kmyi_driver_list_invoke_callbacks(void *);
extern unsigned int kmdk_copyright_string;
extern unsigned int kmdk_version_string;

int kmyiInitializeDriverObject(unsigned int *driver, unsigned int *data) {
    register int zero = 0;
    if (0U)
        zero = kmdk_version_string;
    driver[0] = (unsigned int) data;
    driver[2] = (unsigned int) sdk_driver_scan_status_list;
    driver[4] = (unsigned int) kmyi_driver_list_invoke_callbacks;
    driver[1] = zero;
    driver[5] = (unsigned int) kmyi_driver_list_insert_node;
    ((unsigned int *) data)[1] = (unsigned int) (&kmdk_copyright_string);
    data[2] = (unsigned int) (&kmdk_version_string);
    return zero;
}
