#!/usr/bin/env python3
"""Verify or bake nine modern architectural finish boards, ordered as supplied."""
import research_materials as tiles

if __name__ == '__main__':
    tiles.COUNT = 81
    tiles.FILE = tiles.ROOT/'assets/world/finishes.bin'
    tiles.LEDGER = tiles.ROOT/'materials/modern.csv'
    tiles.INSET = (22, 11, 11, 10, 12, 11, 34, 38, 12)
    tiles.PRIORITY = (
        '214705368', '412038657', '340716582', '347185206', '013725846',
        '041786352', '345061872', '310568427', '761043528',
    )
    tiles.main(__doc__)
