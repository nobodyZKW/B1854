#!/bin/bash
NAMESPACE="${1:-codebase_b1854_app}"
docker build -t "$NAMESPACE" .