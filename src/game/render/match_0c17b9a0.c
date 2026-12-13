/* @unit 0C17B9A0-0C17B9C4 @fill 00 */
int matrix_push_and_load(int);
void matrix_load_extension_identity(void);

int matrix_push_identity(void)
{
    int result;

    result = matrix_push_and_load(0);
    matrix_load_extension_identity();
    return result;
}
