# Git Commit Rules

The Agent MUST strictly follow these rules when performing Git commit operations.

## 1. Author Identity from author.ini

`author.ini` is the authoritative source for commit author identity.

Expected format:

```ini
USER=USER_NAME
MAIL=MAIL_ADDRESS@TARGET.example
```

If `author.ini` does not exist:

- Remind the user that the file is missing
- Offer to help create or complete the file **after obtaining explicit user consent**
- Do NOT create or modify `author.ini` without user confirmation

## 2. Check Changes Before Committing

Run `git status` and `git diff` to verify staged content before committing. Ensure:

- Only stage files related to the current task
- Never commit secrets, credentials, temporary files, or other sensitive/irrelevant content
- Do NOT use `git add .` or `git add -A` for blanket staging

## 3. Commit Message Language

- Use professional computer science terminology in commit messages
- Format: `<type>: <description>`
- Valid `type` values: `feat` / `fix` / `refactor` / `docs` / `chore` / `test` / `perf` / `style`
- `description` must be written in English and concisely describe the technical change
- Example: `feat: implement JWT-based session middleware`

## 4. No Unauthorized Push

- After local commit, do **NOT** run `git push` proactively
- Push **only** when the user gives an **explicit push instruction**
- "Commit" and "push" are separate authorizations; saying "commit" does NOT imply permission to "push"

## 5. No Privacy Data

**STRICTLY PROHIBITED** from committing any content that exposes personal or private information. This is a hard constraint with zero tolerance.

Prohibited data includes but is not limited to:

- System IP addresses
- Phone numbers
- National ID / identity card information
- Zip codes
- Geographic coordinates (latitude / longitude)
- MAC addresses
- API keys / tokens / credentials
- Any other personally identifiable information (PII)

If privacy-sensitive content is detected in staged changes:

- **STOP** the commit immediately
- **Notify** the user of the specific privacy data found
- **Recommend** removing or masking the sensitive content before proceeding
- **NEVER** proceed with the commit until the privacy data is removed
