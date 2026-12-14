#!/usr/bin/env bash
# Publish this repository to GitHub.
#
# Usage:
#   export GITHUB_USER='your-username'
#   export GITHUB_TOKEN='your-personal-access-token'
#   bash push_to_github.sh
#
# Optional environment variables:
#   REPO_NAME   repository name (default: stm32f407-env-monitor)
#   VISIBILITY  public | private (default: public)
#
# The token is used only for the API call and the push URL; it is stripped
# from the remote URL afterwards and never written into the repository.
set -euo pipefail

: "${GITHUB_USER:?set GITHUB_USER to your GitHub username}"
: "${GITHUB_TOKEN:?set GITHUB_TOKEN to a classic PAT with repo scope}"
REPO_NAME="${REPO_NAME:-stm32f407-env-monitor}"
VISIBILITY="${VISIBILITY:-public}"
PROXY="${HTTPS_PROXY:-${https_proxy:-}}"

API="https://api.github.com"
echo "Publishing as ${GITHUB_USER}/${REPO_NAME} (${VISIBILITY})"

curl_args=(-sS -H "Authorization: Bearer ${GITHUB_TOKEN}"
           -H "Accept: application/vnd.github+json"
           -H "X-GitHub-Api-Version: 2022-11-28")
if [ -n "$PROXY" ]; then curl_args=(-x "$PROXY" "${curl_args[@]}"); fi

# Create the repository; if it already exists under this account, reuse it.
http=$(curl "${curl_args[@]}" -o /tmp/_repo_create.json -w "%{http_code}" \
       -X POST "$API/user/repos" \
       -d "{\"name\":\"${REPO_NAME}\",\"visibility\":\"${VISIBILITY}\",\"description\":\"STM32F407 FreeRTOS environment monitor - Keil MDK project\"}")
META=/tmp/_repo_create.json
if [ "$http" = "422" ]; then
  echo "Repository may already exist; checking..."
  http=$(curl "${curl_args[@]}" -o /tmp/_repo_get.json -w "%{http_code}" \
         "$API/repos/${GITHUB_USER}/${REPO_NAME}")
  META=/tmp/_repo_get.json
fi
if [ "$http" != "200" ] && [ "$http" != "201" ]; then
  echo "Failed to prepare repository (HTTP ${http}):"
  cat "$META" 2>/dev/null || true
  exit 1
fi

clone_url=$(python -c "import json; print(json.load(open('$META')).get('clone_url','') or '')" 2>/dev/null || true)
if [ -z "$clone_url" ]; then
  clone_url="https://github.com/${GITHUB_USER}/${REPO_NAME}.git"
fi

push_url="https://${GITHUB_USER}:${GITHUB_TOKEN}@github.com/${GITHUB_USER}/${REPO_NAME}.git"
git remote remove origin 2>/dev/null || true
git remote add origin "$push_url"
if [ -n "$PROXY" ]; then
  git -c http.proxy="$PROXY" -c https.proxy="$PROXY" push -u origin main
else
  git push -u origin main
fi

# Strip credentials from the stored remote URL.
git remote set-url origin "https://github.com/${GITHUB_USER}/${REPO_NAME}.git"
echo "Published: https://github.com/${GITHUB_USER}/${REPO_NAME}"
