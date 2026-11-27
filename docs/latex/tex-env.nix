let pkgs = (builtins.getFlake "nixpkgs").legacyPackages.x86_64-linux; in
pkgs.buildEnv { name = "catalist-tex"; paths = [
  (pkgs.texliveBasic.withPackages (ps: with ps; [
    luatex lualatex-math fontspec luaotfload geometry fancyhdr titlesec xcolor fancyvrb fvextra upquote lineno
    pgf booktabs enumitem graphics-def hyperref caption float parskip setspace needspace tcolorbox
    environ etoolbox trimspaces xstring latexmk listings pdfcol tikzfill
    adjustbox collectbox colortbl multirow ragged2e microtype emptypage tocloft xurl
  ]))
  pkgs.courier-prime pkgs.jetbrains-mono
]; }
