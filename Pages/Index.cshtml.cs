using Microsoft.AspNetCore.Mvc;
using Microsoft.AspNetCore.Mvc.RazorPages;

namespace AnimalFeederStream.Pages;

public class IndexModel : PageModel
{
    private readonly ILogger<IndexModel> _logger;
    private readonly Services.FeedService _feedService;

    public IndexModel(ILogger<IndexModel> logger, Services.FeedService feedService)
    {
        _logger = logger;
        _feedService = feedService;
    }

    public void OnGet()
    {

    }

    public IActionResult OnPostReleaseFood()
    {
        _logger.LogInformation("Food release triggered at {Time}", DateTime.UtcNow);
        
        _feedService.EnqueueFeedCommand();

        return new JsonResult(new { success = true, message = "Food released!" });
    }
}
