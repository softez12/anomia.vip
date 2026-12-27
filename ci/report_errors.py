#!/usr/bin/env python3
"""Post build errors from build.log as a comment on the pushed commit."""
import json, os, re, sys, urllib.request

def main():
    log_path = "build.log"
    lines = []
    try:
        with open(log_path, encoding="utf-8", errors="ignore") as f:
            for line in f:
                if re.search(r"error (C|LNK)\d+|fatal error", line):
                    lines.append(line.strip())
    except FileNotFoundError:
        lines = ["build.log not found"]
    seen = []
    for l in lines:
        if l not in seen:
            seen.append(l)
    body = "Build failed:\n```\n" + "\n".join(seen[:80])[:60000] + "\n```"
    repo = os.environ.get("GITHUB_REPOSITORY", "")
    sha = os.environ.get("GITHUB_SHA", "")
    token = os.environ.get("GH_TOKEN", "")
    if not (repo and sha and token):
        print(body)
        return
    req = urllib.request.Request(
        f"https://api.github.com/repos/{repo}/commits/{sha}/comments",
        data=json.dumps({"body": body}).encode(),
        headers={
            "Authorization": f"Bearer {token}",
            "Accept": "application/vnd.github+json",
            "Content-Type": "application/json",
        },
        method="POST",
    )
    try:
        with urllib.request.urlopen(req) as resp:
            print("comment posted:", resp.status)
    except Exception as e:
        print("failed to post comment:", e)
        print(body)
        sys.exit(1)

if __name__ == "__main__":
    main()
