# GAIA development

- `main`: reserved for hardware-tested firmware. Baseline source is commit `19e3df1`; the last successful pre-workflow build is [run 40](https://github.com/cdcompany-co/gaia-fm1/actions/runs/51091956628) at `7a3365b`. The newer source's first build failed downloading the SDK before compilation; it is not yet verified.
- `dev`: ordinary fixes and BHUMI development.
- `experimental`: risky changes, isolated from development and stable firmware.

Push to dev or experimental to build automatically. The Actions page also supports manual builds. Download the firmware candidate ZIP, check its checksum and CI result, and test on the FM-1 before promoting to main. Never flash a candidate solely because it compiled. Keep a local recovery copy and project backup before updating firmware.

Update `firmware/src/gaia_version.h` for a new GAIA version; don't use the inherited Felucca release switch for GAIA semantic versions. CI retains the existing package identity and boot artwork. The firmware filename contains version, stage, branch, run number and commit. The package includes a memory report, recent commit history, checksum and licenses. Diagnostics are separate; tests failing will mark the run failed even when the candidate compiled.

CI runs the inherited host tests. Intentional GAIA audio changes may differ from upstream golden renders; investigate and review any baseline updates separately. Never regenerate golden hashes simply to make CI green. The memory report warns below 5,000 bytes; existing hard flash/RAM limits stay in place.

No automatic merge, release publication or device flashing is configured.
