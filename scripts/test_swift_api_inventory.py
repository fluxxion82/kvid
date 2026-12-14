"""Tests of swift_api_inventory.py on small fixture headers written in the generated header's layout.

Run: python3 -I -m unittest discover -s scripts -p 'test_*.py'  (scripts/check-local.sh's python part)
"""
import contextlib
import io
import os
import tempfile
import unittest

import swift_api_inventory as inventory

CANCELLATION_NOTE = """/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/"""
EXCEPTION_NOTE = """/**
 * Updates a document.
 *
 * @note This method converts instances of Exception to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/"""


def header(update_note=EXCEPTION_NOTE, extra_member="", decode_error=False):
    decode = ("- (DemoKotlinFloatArray * _Nullable)decodeBytes:(DemoKotlinByteArray *)bytes error:(NSError * _Nullable * _Nullable)error "
              "__attribute__((swift_error(nonnull_error))) __attribute__((swift_name(\"decode(bytes:)\")));") if decode_error else (
              "- (DemoKotlinFloatArray *)decodeBytes:(DemoKotlinByteArray *)bytes __attribute__((swift_name(\"decode(bytes:)\")));")
    return f"""
@interface DemoBase : NSObject
- (instancetype)init __attribute__((unavailable));
@end

__attribute__((swift_name("KotlinByteArray")))
@interface DemoKotlinByteArray : DemoBase
- (int8_t)getIndex:(int32_t)index __attribute__((swift_name("get(index:)")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("Store")))
@interface DemoStore : DemoBase
@property (class, readonly, getter=companion) DemoStoreCompanion *companion __attribute__((swift_name("companion")));
+ (instancetype)alloc __attribute__((unavailable));

/**
 * @note This method converts instances of Exception to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)closeWithCompletionHandler:(void (^)(NSError * _Nullable))completionHandler __attribute__((swift_name("close(completionHandler:)")));

{update_note}
- (void)updateId:(NSString *)id text:(NSString *)text completionHandler:(void (^)(DemoLong * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("update(id:text:completionHandler:)")));
{decode}
{extra_member}
@property (readonly) NSString *path __attribute__((swift_name("path")));
@end

@interface DemoStore (Extensions)
/**
 * @note This method converts all Kotlin exceptions to errors.
*/
- (void)useBlock:(id _Nullable (^)(DemoStore *))block completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("use(block:completionHandler:)")));
@end

__attribute__((swift_name("Embedder")))
@protocol DemoEmbedder
@required
{EXCEPTION_NOTE}
- (void)embedTexts:(NSArray<NSString *> *)texts completionHandler:(void (^)(NSArray<DemoKotlinFloatArray *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("embed(texts:completionHandler:)")));
@end
"""


INVENTORY = [
    ("Embedder", "method", "embedTexts:completionHandler:", "throws", ""),
    ("Store", "method", "closeWithCompletionHandler:", "throws", ""),
    ("Store", "method", "decodeBytes:", "precondition", "an invalid length is a programming error"),
    ("Store", "method", "updateId:text:completionHandler:", "throws", ""),
    ("Store", "method", "useBlock:completionHandler:", "throws", ""),
    ("Store", "property", "companion", "safe", "a constant"),
    ("Store", "property", "path", "safe", "a stored value"),
]


class InventoryTest(unittest.TestCase):
    def run_check(self, header_text, lines, *flags):
        with tempfile.TemporaryDirectory() as tmp:
            h, inv = os.path.join(tmp, "Demo.h"), os.path.join(tmp, "Demo.tsv")
            with open(h, "w", encoding="utf-8") as out:
                out.write(header_text)
            with open(inv, "w", encoding="utf-8") as out:
                out.write("# comment\n" + "".join("\t".join(line) + "\n" for line in lines))
            printed = io.StringIO()
            with contextlib.redirect_stdout(printed):
                code = inventory.main(["check", h, inv, *flags])
        return code, printed.getvalue()

    def assertPasses(self, header_text, lines, *flags):
        code, out = self.run_check(header_text, lines, *flags)
        self.assertEqual(0, code, out)

    def assertFails(self, header_text, lines, reason, *flags):
        code, out = self.run_check(header_text, lines, *flags)
        self.assertEqual(1, code, out)
        self.assertIn(reason, out)

    def test_a_complete_inventory_passes(self):
        self.assertPasses(header(), INVENTORY)

    def test_runtime_types_and_unavailable_members_are_outside_the_surface(self):
        code, out = self.run_check(header(), INVENTORY)
        self.assertIn("Demo: 7 members", out)  # no KotlinByteArray, no Base, no alloc

    def test_an_unannotated_new_declaration_fails(self):  # the gate's first negative control
        new = '- (void)removeId:(NSString *)id completionHandler:(void (^)(NSError * _Nullable))completionHandler __attribute__((swift_name("remove(id:completionHandler:)")));'
        self.assertFails(header(extra_member=new), INVENTORY, "unknown member, not in the inventory: Store method removeId:completionHandler:")

    def test_a_new_property_fails_although_it_has_no_note(self):
        new = '@property (readonly) int32_t size __attribute__((swift_name("size")));'
        self.assertFails(header(extra_member=new), INVENTORY, "unknown member, not in the inventory: Store property size")

    def test_a_removed_annotation_fails(self):  # the gate's second negative control
        self.assertFails(header(update_note=CANCELLATION_NOTE), INVENTORY,
                         "Store method updateId:text:completionHandler:: throws, but the header does not convert Exception to errors")

    def test_a_suspend_member_cannot_be_anything_but_throws(self):
        lines = [("Store", "method", "updateId:text:completionHandler:", "safe", "never fails") if l[2].startswith("updateId") else l for l in INVENTORY]
        self.assertFails(header(), lines, "a suspend member must be throws, not safe")

    def test_a_stale_line_fails(self):
        self.assertFails(header(), INVENTORY + [("Store", "method", "goneWithCompletionHandler:", "throws", "")],
                         "stale inventory line, not in the header: Store method goneWithCompletionHandler:")

    def test_a_plain_throws_needs_an_error_parameter(self):
        lines = [("Store", "method", "decodeBytes:", "throws", "") if l[2] == "decodeBytes:" else l for l in INVENTORY]
        self.assertFails(header(), lines, "Store method decodeBytes:: throws, but the header gives it no NSError out parameter")
        lines = [("Store", "method", "decodeBytes:error:", "throws", "") if l[2] == "decodeBytes:" else l for l in INVENTORY]
        self.assertPasses(header(decode_error=True), lines)

    def test_an_error_parameter_must_be_recorded_as_throws(self):
        lines = [("Store", "method", "decodeBytes:error:", "precondition", "x") if l[2] == "decodeBytes:" else l for l in INVENTORY]
        self.assertFails(header(decode_error=True), lines, "has an NSError out parameter but is precondition")

    def test_reasons_are_required(self):
        lines = [l[:4] + ("",) if l[3] == "safe" and l[2] == "path" else l for l in INVENTORY]
        self.assertFails(header(), lines, "Store property path: safe needs a reason")

    def test_undecided_needs_the_flag(self):
        lines = [l[:3] + ("undecided", "") if l[2] == "path" else l for l in INVENTORY]
        self.assertFails(header(), lines, "Store property path: undecided")
        self.assertPasses(header(), lines, "--allow-undecided")

    def test_duplicates_and_malformed_lines_fail(self):
        self.assertFails(header(), INVENTORY + [INVENTORY[0]], "is listed twice")
        self.assertFails(header(), INVENTORY + [("Store", "method", "x")], "3 fields, expected 5")
        self.assertFails(header(), INVENTORY[:-1] + [("Store", "property", "path", "fine", "")], "unknown disposition 'fine'")

    def test_generate_writes_an_inventory_the_check_accepts_with_the_flag(self):
        with tempfile.TemporaryDirectory() as tmp:
            h, inv = os.path.join(tmp, "Demo.h"), os.path.join(tmp, "Demo.tsv")
            with open(h, "w", encoding="utf-8") as out:
                out.write(header())
            with contextlib.redirect_stdout(io.StringIO()):
                self.assertEqual(0, inventory.main(["generate", h, inv]))
                self.assertEqual(1, inventory.main(["check", h, inv]))
                self.assertEqual(0, inventory.main(["check", h, inv, "--allow-undecided"]))
            with open(inv, encoding="utf-8") as stream:
                text = stream.read()
            self.assertIn("Store\tmethod\tupdateId:text:completionHandler:\tthrows\t", text)
            self.assertIn("Store\tproperty\tpath\tundecided\t", text)


if __name__ == "__main__":
    unittest.main()
