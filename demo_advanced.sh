#!/bin/bash
# MyShell++ Demo Script
# Shows off all the advanced features

echo "════════════════════════════════════════════════════════════"
echo "       🚀 MyShell++ Advanced Features Demo 🚀"
echo "════════════════════════════════════════════════════════════"
echo ""

cd /home/jatin/custom_linux_shell

echo "▶ Testing Variables..."
echo "─────────────────────────────────────────────────────────────"
cat << 'EOF' | ./build/myshell
var x=100
var y=200
var name="MyShell++"
var version=2.0
var
exit
EOF

echo ""
echo "▶ Testing Aliases..."
echo "─────────────────────────────────────────────────────────────"
cat << 'EOF' | ./build/myshell
alias ll='ls -la'
alias gs='git status'
alias ..='cd ..'
alias
exit
EOF

echo ""
echo "▶ Testing Configuration..."
echo "─────────────────────────────────────────────────────────────"
cat << 'EOF' | ./build/myshell
config get prompt
config get history_size
config set history_size 5000
config get history_size
exit
EOF

echo ""
echo "▶ Testing Plugin System..."
echo "─────────────────────────────────────────────────────────────"
cat << 'EOF' | ./build/myshell
plugin load examples/example_plugin.so
hello World from MyShell++
plugin list
plugin unload hello
exit
EOF

echo ""
echo "▶ Testing Combined Features..."
echo "─────────────────────────────────────────────────────────────"
cat << 'EOF' | ./build/myshell
var user=Jatin
var project=MyShell++
echo User: $user
echo Project: $project
alias show='echo Advanced Shell Demo'
show
exit
EOF

echo ""
echo "════════════════════════════════════════════════════════════"
echo "            ✅ MyShell++ Demo Complete! ✅"
echo "════════════════════════════════════════════════════════════"
echo ""
echo "🎯 What was demonstrated:"
echo "  ✓ Scripting variables (int & string)"
echo "  ✓ Command aliases"
echo "  ✓ Configuration system"
echo "  ✓ Dynamic plugin loading"
echo "  ✓ Variable expansion"
echo ""
echo "📚 To explore more:"
echo "  • Read MYSHELL_PLUS_PLUS.md"
echo "  • Create your own plugins"
echo "  • Write custom functions"
echo "  • Customize ~/.myshellrc"
echo ""
