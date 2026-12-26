import tempfile
import unittest
from pathlib import Path

from audit_public import linked_image, regional_images
from cmp_rom import BASE


class LinkedAuditTests(unittest.TestCase):
    def test_overlap_and_unmapped_bytes(self):
        rows = [dict(name='a', address=BASE, extent_bytes=2, kind='semantic'),
                dict(name='b', address=BASE + 1, extent_bytes=2, kind='asm')]
        result = linked_image(b'axcy', b'abcd', rows)
        self.assertEqual(result['similarity_percent'], 50)
        self.assertEqual(result['outside_function_bytes'], 1)
        self.assertEqual([(r['kind'], r['differing_bytes']) for r in result['unmatched']],
                         [('semantic', 1), ('asm', 1)])
        self.assertEqual(linked_image(b'abcd', b'abcd', rows)['unmatched'], [])

    def test_empty_or_truncated_image_is_not_a_match(self):
        for image, retail in [(b'', b''), (b'a', b'ab'), (b'ab', b'a')]:
            with self.assertRaises(ValueError):
                linked_image(image, retail)

    def test_scoped_link_is_not_full_image_evidence(self):
        with tempfile.TemporaryDirectory() as tmp:
            layout = Path(tmp) / 'build/usa/link-src/source-layout.json'
            layout.parent.mkdir(parents=True)
            layout.write_text('{"requested":["a.cpp"],"sources":["a.cpp"]}')
            with self.assertRaisesRegex(ValueError, 'full link-src'):
                regional_images(Path(tmp), 'usa', [])


if __name__ == '__main__':
    unittest.main()
