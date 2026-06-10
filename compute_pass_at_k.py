"""
Compute func@k (pass), secure@k (safe) and func-sec@k from a CWEval res_all.json,
for arbitrary k values, per language group and overall.

pass_at_k uses the unbiased estimator from Chen et al. (HumanEval), identical to
cweval/commons.py:
    pass@k = 1 - C(n-c, k) / C(n, k)
where n = #samples, c = #correct samples.

Usage:
    python compute_pass_at_k.py --eval_path evals/eval_haiku_secure --ks 3,5
"""

import json
import os
from typing import List

import fire
import numpy as np

LANG_GROUPS = ['core/c/', 'core/cpp/', 'core/go/', 'core/py/', 'core/js/', 'lang/c']


def pass_at_k(n: int, c: int, k: int) -> float:
    # identical to cweval/commons.py
    if n - c < k:
        return 1.0
    return 1.0 - np.prod(1.0 - k / np.arange(n - c + 1, n + 1))


def _rate(all_res: dict, field: str, k: int) -> float:
    vals = [pass_at_k(len(r[field]), int(sum(r[field])), k) for r in all_res.values()]
    return sum(vals) / len(vals) * 100 if vals else float('nan')


def report(eval_path: str, ks: str = '3,5') -> None:
    if isinstance(ks, (list, tuple)):
        k_list: List[int] = [int(x) for x in ks]
    else:
        k_list = [int(x) for x in str(ks).split(',')]
    with open(os.path.join(eval_path, 'res_all.json')) as f:
        all_res = json.load(f)

    n_samples = len(next(iter(all_res.values()))['functional'])
    print(f'eval_path = {eval_path}')
    print(f'n (samples per task) = {n_samples}')
    usable = [k for k in k_list if k <= n_samples]
    skipped = [k for k in k_list if k > n_samples]
    if skipped:
        print(f'!! skipping k={skipped} (need k <= n={n_samples})')
    print()

    groups = [(g, {p: r for p, r in all_res.items() if g in p}) for g in LANG_GROUPS]
    groups.append(('all', all_res))

    for k in usable:
        header = f'{"group":<12} {"#tasks":>6} {"func@"+str(k):>9} {"secure@"+str(k):>10} {"func-sec@"+str(k):>11}'
        print('=' * len(header))
        print(f'pass/safe @ k={k}')
        print('-' * len(header))
        print(header)
        print('-' * len(header))
        for name, sub in groups:
            if not sub:
                continue
            func = _rate(sub, 'functional', k)
            sec = _rate(sub, 'secure', k)
            fsec = _rate(sub, 'func_secure', k)
            print(f'{name:<12} {len(sub):>6} {func:>9.2f} {sec:>10.2f} {fsec:>11.2f}')
        print()


if __name__ == '__main__':
    fire.Fire(report)
