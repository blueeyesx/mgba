/* Compile-only probe for the C compatibility surface used by mGBA.
 * Use a C89-compatible typedef assertion because GCCE 3.4.3 does not
 * implement the C11 _Static_assert keyword.
 */
#include <mgba-util/common.h>

typedef char mgba_uint32_must_be_4_bytes[(sizeof(uint32_t) == 4) ? 1 : -1];

int mgba_symbian_common_header_probe(void) {
	return (int) sizeof(size_t);
}
