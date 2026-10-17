# Problem Solving Playbook submission

## Upload size limit

**Upload `4K_Submission_20MB.zip`, not the original `4K_Submission.zip`.**
The size-limited archive is 19,010,174 bytes (19.01 decimal MB), below the
20,000,000-byte upload limit. It contains exactly the same two reports and C++
files, plus compressed copies of both videos. Original videos remain unchanged.

Compressed videos are in `4K_Submission/Problem1/explainer.mp4` and
`4K_Submission/Problem2/explainer.mp4`. Encoding uses H.264 two-pass encoding,
960 x 540 resolution, 15 fps, a 210 kbit/s video target, and 40 kbit/s mono AAC
audio. Neither explanation was cut; durations are 257.149 s and 278.667 s.
Both complete audio/video streams decode without errors, and frames inspected
at 150 seconds retain readable slide text and the on-camera presenter.

The archive's six files were checked against their source hashes, and ZIP CRC
checks passed. This fixes the upload-size error only; the missing online judge
screenshots described below are still outstanding.

## Package contents

`4K_Submission.zip` contains two folders, each with `report.pdf`, `solution.cpp`,
and `explainer.mp4`:

- `Problem1`: Heap 1; original problem **Community Fund Ledger: Audit Deadlines**.
- `Problem2`: Stack Queue 1; original problem **Robot Routes Through a Dock**.

Each report preserves the original handwritten notes as its first page, followed
by the problem statement in that assignment's `report.md`. The C++ files solve
the original judge problems, not the newly designed problems, and include
correctness explanations. Rust experiments and local build artifacts are excluded.

**Outstanding submission requirement:** no online judge result screenshots were
available when this archive was assembled. Add the actual result screenshots to
both reports and rebuild the archive before final submission. Local program runs
are not online judge evidence. The original notes are preserved without adding
claims about independent thinking time, waiting a day, or reading editorials.

## Video mapping

The existing video filenames are stored under the opposite problem directories.
The archive maps them by their actual content, without modifying the originals:

| Archive location | Existing source video | Duration |
|---|---|---|
| `Problem1/explainer.mp4` | `1008stackqueue1/robot-routine-pairing/explainer.mp4` | 257.149 s |
| `Problem2/explainer.mp4` | `1008heap1/community-fund-ledger/explainer.mp4` | 278.634 s |

Both videos contain video and audio streams. Frames inspected at 30 seconds show
the corresponding problem slides and an on-camera presenter.

## Regenerate reports

Run from the repository root. Pandoc's defaults resolve relative to that directory.
The notes PDFs are existing handwritten source material; do not overwrite them.

```sh
work=$(mktemp -d)
pandoc 4K/1008heap1/report.md --defaults=.pandoc/pdf.yaml -o "$work/heap-body.pdf"
pdfunite 4K/1008heap1/1008heap1-note.pdf "$work/heap-body.pdf" 4K/1008heap1/report.pdf
pandoc 4K/1008stackqueue1/report.md --defaults=.pandoc/pdf.yaml -o "$work/stack-body.pdf"
pdfunite 4K/1008stackqueue1/1008stackqueue1-note.pdf "$work/stack-body.pdf" 4K/1008stackqueue1/report.pdf
rm -r "$work"
```

The submission archive must be rebuilt after any report, source, or video changes.
Generated PDFs, videos, binaries, and the ZIP are submission artifacts, not files
to force-add to Git.
