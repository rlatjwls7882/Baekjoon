import json
from pathlib import Path
import tempfile
import unittest

from update_README import build_readmes


class IndexTests(unittest.TestCase):
    def test_partial_update_recovers_all_counts_without_rewriting_other_ranges(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            metadata = {}
            for number in ('01000', '02000', '02001'):
                folder = root / (number[:2] + 'xxx') / number
                folder.mkdir(parents=True)
                (folder / (number + '.cpp')).touch()
                metadata[number] = {'title': number, 'level': None}
            (root / 'problems.json').write_text(json.dumps(metadata), encoding='utf-8')
            full = build_readmes(root)
            for old in (None, 'broken summary', full[Path('README.md')].replace('| 2 |', '| 1 |')):
                if old is not None:
                    (root / 'README.md').write_text(old, encoding='utf-8')
                partial = build_readmes(root, '01xxx')
                self.assertEqual(set(partial), {Path('README.md'), Path('01xxx/README.md')})
                for path, content in partial.items():
                    self.assertEqual(content, full[path])
