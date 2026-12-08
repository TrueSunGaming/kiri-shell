{ inputs, self, ... }: {
  perSystem =
    { pkgs, system, ... }:
    let
      kiri-shell = pkgs.callPackage ./_package.nix {
        quickshell = pkgs.quickshell;
        src = self;
      };
    in
    {
      packages = {
        default = kiri-shell;
        inherit kiri-shell;
      };

      apps.default = {
        type = "app";
        program = "${kiri-shell}/bin/kiri-shell";
      };
    };
}
