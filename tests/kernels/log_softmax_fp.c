/*
 * From the repository root:
 * cc -std=c99 -ITinyEngine/include -Iexamples/openmv_face_mask_detection/codegen/Include \
 *    tests/kernels/log_softmax_fp.c TinyEngine/src/kernels/fp_backward_op/log_softmax_fp.c -lm -o /tmp/test_log_softmax
 */
#include "tinyengine_function_fp.h"

int main(void) {
    // Adding the same constant to every logit must leave the result unchanged.
    const float logits[] = {0.f, 1.f, 2.f, -1002.f, -1001.f, -1000.f, -1000.f, -1000.f, -1000.f};
    float output[9];
    if (LogSoftmax(logits, 1, 3, 3, output, 1, 3, 3) != STATE_SUCCESS_fp) {
        return 1;
    }

    for (int row = 0; row < 3; ++row) {
        double total = 0.;
        for (int c = 0; c < 3; ++c) {
            const float value = output[3 * row + c];
            if (!isfinite(value)) {
                fprintf(stderr, "Nonfinite log probability at row %d, channel %d\n", row, c);
                return 1;
            }
            if (row == 1 && fabs(value - output[c]) > 1e-6) {
                return 1;
            }
            if (row == 2 && fabs(value + log(3.)) > 1e-6) {
                return 1;
            }
            total += exp(value);
        }
        if (fabs(total - 1.) > 1e-6) {
            return 1;
        }
    }
    return 0;
}
