# Versioning Policy — SemVer Tag Governance

> [!CAUTION]
> **FLASH GATE — read this before every firmware upload.**
>
> Building for compilation testing is fine without tagging.
> But **before flashing to hardware**, if the firmware includes **any** new
> functionality since the last tag:
> 1. Get the next tag from the script — **never work it out by hand**
>    (`git tag --sort=-version:refname` ranks `dev` above `beta` and gives
>    the wrong answer):
>    `python3 framework/scripts/next_version.py --fetch --channel dev`
> 2. Tag it:
>    - **Same PATCH as the current highest tag** (continuing a dev series):
>      `python3 framework/scripts/next_version.py --channel dev --tag --push`.
>      This is **autonomous** — `dev` tags do not require user approval.
>    - **Opens a new PATCH** (the highest tag is a `beta`, `rc`, or `stable`, so
>      that PATCH is closed and all `dev` tags for that PATCH are superseded):
>      the script refuses to tag. **STOP and ask the user** to approve the
>      suggested tag; once they do, re-run with `--new-series`. Incrementing
>      PATCH requires user approval.
> 3. Rebuild (so `framework/scripts/inject_version.py` picks up the new tag at compile time)
> 4. **Then** flash.
>
> Channel precedence (low → high): `dev < beta < rc < stable`.
> Once a PATCH reaches `beta`, `rc`, or `stable`, all `dev` tags for that PATCH
> are superseded. New `dev` work MUST open the next PATCH series
> (`--new-series`, requiring user approval).
>
> Skip this step **only** if the firmware contains NO new functionality.
>
> **The sequence is: Tag → Build → Flash. Never flash an untagged build.**

### Pre-flash checklist

Before calling `pio_flash`, `upload_firmware`, `agent_flash_monitor_verify`,
or any esptool/OTA upload command, stop and verify:

- [ ] Does this firmware contain new functionality since the last `dev` tag?
- [ ] If yes: what does `python3 framework/scripts/next_version.py --fetch --channel dev` say?
- [ ] If it opens a new PATCH: have I asked the user to approve it before passing `--new-series`?
- [ ] Have I tagged, pushed, **and rebuilt** so `framework/scripts/inject_version.py` bakes in the version?
- [ ] `curl /api/system` after boot — does `firmware_version` match the new tag?

---

## Quick Reference

| Tag format               | Channel     | Agent can tag?                         | Requires user?                                                   |
|--------------------------|-------------|----------------------------------------|------------------------------------------------------------------|
| `v0.X.Y-dev.N`           | Dev         | ✅ Yes (same PATCH)                    | Only to open a new PATCH (`--new-series`)                        |
| `v0.X.Y-beta.N`          | Beta        | ✅ Yes (within open beta series)       | Only to promote `dev` → `beta` or open new PATCH (`--new-series`) |
| `v0.X.Y-rc.N` / `v0.X.Y` | RC / Stable | ❌ No                                  | Yes                                                              |

| Action                                     | Agent autonomy                             | Requires user approval               |
|--------------------------------------------|--------------------------------------------|--------------------------------------|
| Increment `dev` series                     | ✅ Yes (`--channel dev --tag --push`)      | No                                   |
| Increment open `beta` series               | ✅ Yes (`--channel beta --tag --push`)     | No                                   |
| Promote `dev` → `beta` (`--new-series`)    | ❌ No (`--new-series` only after approval) | Yes                                  |
| Open a new `PATCH` (`--new-series`)        | ❌ No (`--new-series` only after approval) | Yes                                  |
| Create `rc` / `stable` tag                 | ❌ No                                      | Yes                                  |
| Increment `MINOR` / `MAJOR`                | ❌ No                                      | Yes                                  |
| Run `deploy_release.py` (`dev` / `beta`)   | ✅ Yes* (via `key-manager` `--passphrase-env`) | Only for explicit `key-manager` setup |
| Run `deploy_release.py` (`rc` / `stable`)  | ❌ No*                                     | Yes (User runs CLI)                  |

* **Non-interactive `dev`/`beta` deploys via `key-manager`:** Running `framework/scripts/deploy_release.py` non-interactively with `--passphrase-env` is permitted for `dev` and `beta` releases **only** after explicit user setup of the signing passphrase in `key-manager`. For `rc` and `stable` deploys (or whenever `key-manager` `--passphrase-env` has not been explicitly configured by the user), **agents MUST NEVER execute `deploy_release.py` directly** — the private key prompts for an interactive passphrase on `openssl`, which causes background agent tasks to hang indefinitely. Always output the exact CLI command and ask the user to run it in their terminal.

> [!NOTE]
> **Deploy is a separate decision from build+flash.** The user builds, flashes,
> and validates on hardware. If satisfied, `deploy_release.py` signs and publishes
> the release. Agents should not assume that a successful build+flash means the
> user wants to deploy — wait for the user to explicitly request deployment.

## Mechanical Enforcement

This rule is **enforced by a `PreToolUse` lifecycle hook** (`.agents/hooks.json`
→ `flash-tag-gate`). The hook runs before every `pio_flash`, `upload_firmware`,
and `agent_flash_monitor_verify` MCP call and will **hard-deny** the flash if
HEAD has untagged commits. The denial message includes the exact tag command to
run.

The agent does not need to remember this checklist — the runtime will block it.
The rule text above remains as educational context explaining *why* tagging
matters and the conventions for tag formats.

## Full Policy Reference

For tag anatomy, three-tier release model, decision tree, and tag hygiene
rules see: [`framework/docs/developer/versioning-policy.md`](../../framework/docs/developer/versioning-policy.md)
