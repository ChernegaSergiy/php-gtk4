--TEST--
FileDialog cancellation delivers single-use results for the matching operation
--EXTENSIONS--
gtk4
--SKIPIF--
<?php if (!Gtk\init()) die('skip no display available'); ?>
--ENV--
GTK_USE_PORTAL=0
GDK_DEBUG=no-portals
GSETTINGS_BACKEND=memory
--FILE--
<?php
$app = new Gtk\Application(null, Gio\ApplicationFlags::NON_UNIQUE);
$app->connect('activate', function ($app) {
    $window = new Gtk\ApplicationWindow($app);
    $window->present();
    $dialog = new Gtk\FileDialog();
    $operations = ['selectFolder', 'open', 'save', 'openMultiple', 'selectMultipleFolders'];
    $next = function () use (&$next, &$operations, $dialog, $window, $app) {
        if (!$operations) {
            $app->quit();
            return;
        }
        $operation = array_shift($operations);
        $dialog->$operation($window, function ($source, $result) use ($operation, $dialog, &$next) {
            $finish = $operation . 'Finish';
            $other = $operation === 'open' ? 'saveFinish' : 'openFinish';
            foreach ([[$source, $other], [new Gtk\FileDialog(), $finish]] as [$target, $method]) {
                try {
                    $target->$method($result);
                    echo "unexpected result\n";
                } catch (ValueError $e) {}
            }
            if ($source === $dialog && $source->$finish($result) === null) {
                echo "$operation cancelled\n";
            }
            try {
                $source->$finish($result);
                echo "reused result\n";
            } catch (ValueError $e) {}
            $next();
        });
        try {
            $dialog->open(null, fn() => null);
            echo "overlapping request\n";
        } catch (Error $e) {}
        $dialog->cancel();
    };
    $next();
});
$app->run();
?>
--EXPECT--
selectFolder cancelled
open cancelled
save cancelled
openMultiple cancelled
selectMultipleFolders cancelled
