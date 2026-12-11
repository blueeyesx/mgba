/* Compile-only probe for the C compatibility surface used by mGBA.
 * This intentionally exercises common.h as C (not C++) and expands the
 * static_assert macro so GCCE 3.4.3 incompatibilities are visible in CI.
 */
#include <mgba-util/common.h>

static_assert(sizeof(uint32_t) == 4, "mGBA requires 32-bit uint32_t");

int mgba_symbian_common_header_probe(void) {
	return (int) sizeof(size_t);
}
